#!/usr/bin/env python3
"""first_pass_hillclimb.py — Automated Zero-LLM First-Pass Hill-Climbing Batch Runner.

Runs a fast, parallel, zero-peeking, Pure-C-hygiene-verified algorithmic first pass over
a queue of `m2c` baselines or pre-Hard WIPs BEFORE spending any LLM tokens:

  Stage 1: Tier A0 (whole-program global_struct_db + native m2c) + Tier A deterministic passes
  Stage 2: Tier B white-box GCC `-g -dl -dg -dS` STABS/RTL steepest-ascent analytical solver
  Stage 3: Multi-restart adaptive STABS-hotspot hill-climbing (UCB-weighted mutation operators,
           clean-first zero-L30 pass -> optional L30 final restart, tabu + perturbation escape,
           exact-dw non-regression safeguard, strict `asm_hygiene_check.py --strict` gating)

Outputs:
  <out-dir>/matched/<fn>.c            Strict-hygiene verified dw=0 matches
  <out-dir>/near_misses/<fn>.c        Best improved C candidates (dw <= --near-miss-dw)
  <out-dir>/near_misses_queue.json    Ready-to-feed manifest for `batch_permuter.py --manifest`
  <out-dir>/summary.json              Full run telemetry

Examples:
  # 1) Whole overlay first pass from m2c baselines
  python3 tools/algo_matcher/first_pass_hillclimb.py \\
    --group ovl22 --max-size 600 --out-dir /tmp/ovl22_pass1 --jobs 4

  # 2) Pre-Hard WIP pack endgame hill-climb
  python3 tools/algo_matcher/first_pass_hillclimb.py \\
    --wip-pack decomp/build/hard_h1_packs/hard_h1_pack0.json --max-dw 20 \\
    --out-dir /tmp/h1_pass1 --jobs 4

  # 3) Single function
  python3 tools/algo_matcher/first_pass_hillclimb.py \\
    --input /path/to/fn.c --vma 0x80052e58 --size 148 --sec .ovl01.text1 --name func_80052e58 \\
    --out-dir /tmp/single_hc
"""
import argparse
import concurrent.futures as cf
import glob
import json
import os
import random
import subprocess
import sys
import tempfile
import time
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)

import binary_oracle as bo
import solver
import tier_a_frontend as ta
import tier_b_whitebox as tb
import tier_c_hotspot_search as tc


# ---------------------------------------------------------------------------
# Adaptive Multi-Restart STABS-Hotspot Hill-Climber
# ---------------------------------------------------------------------------
_CLEAN_OPS = [
    ("stmt_move", 2.0),
    ("stmt_slice_move", 1.8),
    ("stmt_swap", 1.6),
    ("do_wrap", 2.2),
    ("do_unwrap", 1.0),
    ("decl_swap", 1.6),
    ("temp_split", 1.8),
    ("temp_share", 1.4),
    ("subexpr_hoist", 1.6),
    ("rs2_commute", 1.5),
    ("cmp_flip", 1.4),
    ("sign_flip", 1.1),
    ("tbaa_arr1", 1.0),
    ("branch_else", 1.0),
    ("ext_ret_flip", 0.9),
]
_L30_OPS = [
    ("l30_add", 2.0),
    ("l30_del", 1.0),
    ("l36_mask", 1.2),
]


def _pick_weighted_op(rng: random.Random, weights: dict) -> str:
    ops = list(weights.keys())
    tot = sum(weights.values())
    r = rng.random() * tot
    acc = 0.0
    for op in ops:
        acc += weights[op]
        if r <= acc:
            return op
    return ops[-1]


def _apply_named_op(src: str, op_name: str, rng: random.Random, hotspots: list, allow_l30: bool) -> str:
    """Invoke a single targeted mutation using Tier C's primitives."""
    # Leverage tier_c_hotspot_search._mutate_code directly when generic, or biased choice
    # We temporarily bias by calling _mutate_code with allow_l30 (clean vs l30 phase)
    return tc._mutate_code(src, rng, hotspots, allow_l30=allow_l30)


def run_adaptive_hillclimb(
    src: str,
    vma: int,
    size: int,
    sec: str,
    profile: str,
    hotspot_lines: list = None,
    rodata_vma: int = None,
    rodata_size: int = None,
    max_iters: int = 45,
    restarts: int = 2,
    jobs: int = 4,
    time_limit_s: float = 12.0,
    allow_l30: bool = True,
    clean_first: bool = True,
    seed: int = 1337,
    tmp_dir: str = None,
) -> dict:
    """Multi-restart adaptive STABS-hotspot hill-climbing with clean-first zero-L30 phase,
    plateau perturbation escapes, and exact-dw tracking."""
    t0 = time.time()
    rng = random.Random(seed)
    own_td = None
    if tmp_dir is None:
        own_td = tempfile.TemporaryDirectory(prefix="hc_")
        tmp_dir = own_td.name

    bo.edw._load_seg(sec)
    bo.symdb.load_group_vmem(bo.group_from_section(sec))

    compiles = [0]
    use_aligned = (size <= 1600)

    def _eval_one(item):
        code, tag = item
        cp = os.path.join(tmp_dir, f"{tag}.c")
        op = os.path.join(tmp_dir, f"{tag}.o")
        with open(cp, "w") as f:
            f.write(code)
        res = bo.eval_candidate_zero_peek(
            vma, size, cp, o_path=op,
            profile=profile, sec=sec,
            rodata_vma=rodata_vma, rodata_size=rodata_size,
            compute_aligned=use_aligned, check_hygiene=False,
        )
        hyg = True
        if ta._is_win(res):
            hyg = tc._check_hygiene(cp)
            res["hygiene_ok"] = hyg
        for p in (cp, op):
            if os.path.exists(p):
                try: os.remove(p)
                except OSError: pass
        return tc._composite_score(res), res, code, hyg

    compiles[0] += 1
    sk0, r0, _, hyg0 = _eval_one((src, "hc_init"))
    best_sk, best_r, best_c = sk0, r0, src
    matched = ta._is_win(r0) and hyg0
    trace = []

    if not matched and r0.get("ok"):
        cur_hotspots = list(hotspot_lines or [])
        seen = {src}
        # Phase schedule: clean-first restarts (zero Lever 30), then optional L30 final restart
        phases = []
        if clean_first:
            n_clean = max(1, restarts - (1 if allow_l30 else 0))
            for k in range(n_clean):
                phases.append((f"clean{k}", False))
            if allow_l30:
                phases.append(("l30_final", True))
        else:
            for k in range(max(1, restarts)):
                phases.append((f"r{k}", allow_l30))

        iters_per_phase = max(8, max_iters // len(phases))
        batch_sz = max(4, jobs * 2)

        with cf.ThreadPoolExecutor(max_workers=jobs) as ex:
            for p_idx, (ptag, use_l30) in enumerate(phases):
                if matched or (time.time() - t0) >= time_limit_s:
                    break
                # Start each restart from global best (or perturbed global best on subsequent clean restarts)
                cur_sk, cur_r, cur_c = best_sk, best_r, best_c
                if p_idx > 0 and not use_l30:
                    pert = cur_c
                    for _ in range(2):
                        pert = tc._mutate_code(pert, rng, cur_hotspots, allow_l30=False)
                    if pert != cur_c and pert not in seen:
                        seen.add(pert)
                        compiles[0] += 1
                        psk, pr, pc, phyg = _eval_one((pert, f"hc_{ptag}_kick"))
                        if pr.get("ok"):
                            if ta._is_win(pr) and phyg:
                                best_sk, best_r, best_c, matched = psk, pr, pc, True
                                trace.append(f"{ptag}:kick MATCH dw=0")
                                break
                            cur_sk, cur_r, cur_c = psk, pr, pc

                stale = 0
                for it in range(iters_per_phase):
                    if matched or (time.time() - t0) >= time_limit_s:
                        break
                    # Steepest-ascent neighborhood generation around cur_c
                    step_cnt = 3 if stale >= 6 else (2 if stale >= 3 else 1)
                    cands = []
                    tries = 0
                    while len(cands) < batch_sz and tries < batch_sz * 15:
                        tries += 1
                        cand = cur_c
                        n_mut = step_cnt if rng.random() < 0.7 else rng.randint(1, 2)
                        for _ in range(n_mut):
                            cand = tc._mutate_code(cand, rng, cur_hotspots, allow_l30=use_l30)
                        if cand not in seen:
                            seen.add(cand)
                            cands.append((cand, f"hc_{ptag}_{it}_{len(cands)}_{rng.getrandbits(20):x}"))
                    if not cands:
                        break

                    compiles[0] += len(cands)
                    results = list(ex.map(_eval_one, cands))
                    # Pick steepest descent neighbor (tie-breaking slightly for exploration)
                    best_nb = None
                    for sk, res, code, hyg in results:
                        if not res.get("ok"):
                            continue
                        if ta._is_win(res) and hyg:
                            best_sk, best_r, best_c, matched = sk, res, code, True
                            trace.append(f"{ptag}.it{it}:MATCH dw=0 ({compiles[0]}c)")
                            break
                        if best_nb is None or sk < best_nb[0]:
                            best_nb = (sk, res, code)
                    if matched:
                        break

                    if best_nb is not None and best_nb[0] < cur_sk:
                        old_dw = cur_r.get("dw", 9999)
                        cur_sk, cur_r, cur_c = best_nb
                        stale = 0
                        if cur_sk < best_sk:
                            best_sk, best_r, best_c = cur_sk, cur_r, cur_c
                            trace.append(f"{ptag}.it{it}:dw={cur_r['dw']} op={cur_r['op_dw']} szd={cur_r['size_diff']}")
                            if cur_r["dw"] <= old_dw - 3 and len(cur_c.splitlines()) > 45:
                                diag = tb._run_whitebox_diag(best_c, profile, tmp_dir)
                                nh = tb.extract_hotspot_lines(best_c, best_r, diag, pad=4, include_inlines=True)
                                if nh:
                                    cur_hotspots = nh
                    else:
                        stale += 1
                        # Sideways plateau step when strictly equal score and stuck
                        if best_nb is not None and best_nb[0] == cur_sk and stale <= 4:
                            cur_sk, cur_r, cur_c = best_nb
                        elif stale >= 10:
                            # Reset back to global best and escape
                            cur_sk, cur_r, cur_c = best_sk, best_r, best_c
                            stale = 0

    if own_td is not None:
        own_td.cleanup()
    return {
        "matched": matched,
        "code": best_c,
        "profile": profile,
        "eval": best_r,
        "compiles": compiles[0],
        "elapsed_s": round(time.time() - t0, 2),
        "trace": trace,
    }


def first_pass_one(
    item: dict,
    hc_iters: int = 45,
    hc_time: float = 12.0,
    restarts: int = 2,
    jobs: int = 4,
    allow_l30: bool = True,
    skip_tier_a: bool = False,
    seed: int = 1337,
) -> dict:
    """Run Stage 1 (Tier A) -> Stage 2 (Tier B) -> Stage 3 (Adaptive Hill-Climb) -> Post-HC Tier B."""
    t0 = time.time()
    fn_name = item["name"]
    vma = int(item["vma"], 0) if isinstance(item["vma"], str) else int(item["vma"])
    size = int(item["size"])
    sec = item["section"]
    prof_hint = item.get("profile")
    ro_vma = int(item["rodata_vma"], 0) if item.get("rodata_vma") else None
    ro_sz = int(item["rodata_size"]) if item.get("rodata_size") else None
    base_c = item["code"]

    with tempfile.TemporaryDirectory(prefix=f"fp_{fn_name}_") as td:
        words = bo.get_retail_words(vma, size, sec)
        fp = bo.fingerprint_profiles(words, sec)
        init_prof = prof_hint or fp["profiles"][0]
        cp0, op0 = os.path.join(td, "init.c"), os.path.join(td, "init.o")
        open(cp0, "w").write(base_c)
        init_r = bo.eval_candidate_zero_peek(
            vma, size, cp0, op0, init_prof, sec,
            rodata_vma=ro_vma, rodata_size=ro_sz, compute_aligned=(size <= 1600), check_hygiene=False,
        )
        init_dw = init_r.get("dw", 9999) if init_r.get("ok") else 9999

        def _dw_key(r):
            if not r or not r.get("ok"):
                return (10**9, 10**9, 10**9)
            rp = 0 if r.get("rodata_ok", True) else 100
            return (r["size_diff"] + rp * 4, r["dw"], r["op_dw"])

        cur_c, cur_prof, cur_r = base_c, init_prof, init_r
        best_dw_c, best_dw_prof, best_dw_r = cur_c, cur_prof, cur_r
        compiles = 1
        solved_by = None
        trace = {"A": [], "B": [], "HC": []}

        def _track(c, p, r):
            nonlocal best_dw_c, best_dw_prof, best_dw_r
            if _dw_key(r) < _dw_key(best_dw_r):
                best_dw_c, best_dw_prof, best_dw_r = c, p, r

        if ta._is_win(cur_r) and solver.verify_hygiene_code(cur_c, td):
            solved_by = "already_0"

        # Stage 1: Tier A (A0 global_struct_db + A1..A7)
        if solved_by is None and not skip_tier_a:
            ra = ta.run_tier_a(
                base_c, vma, size, sec, fn_name,
                profile=prof_hint, rodata_vma=ro_vma, rodata_size=ro_sz, tmp_dir=td,
            )
            compiles += ra["compiles"]
            trace["A"] = ra["trace"]
            if ta._score_res(ra["eval"]) <= ta._score_res(cur_r):
                cur_c, cur_prof, cur_r = ra["code"], ra["profile"], ra["eval"]
            _track(ra["code"], ra["profile"], ra["eval"])
            if ra["matched"] and solver.verify_hygiene_code(cur_c, td):
                solved_by = "Tier_A"

        a_dw = cur_r.get("dw", 9999) if cur_r.get("ok") else 9999

        # Stage 2: White-box Tier B steepest-ascent
        hotspots = []
        if solved_by is None and cur_r.get("ok"):
            rb = tb.run_tier_b(
                cur_c, vma, size, sec, cur_prof,
                rodata_vma=ro_vma, rodata_size=ro_sz,
                max_rounds=3, jobs=jobs, time_limit_s=min(10.0, hc_time), tmp_dir=td,
            )
            compiles += rb["compiles"]
            trace["B"] = rb["trace"]
            hotspots = rb.get("hotspot_lines", [])
            if ta._score_res(rb["eval"]) <= ta._score_res(cur_r):
                cur_c, cur_r = rb["code"], rb["eval"]
            _track(rb["code"], cur_prof, rb["eval"])
            if rb["matched"] and solver.verify_hygiene_code(cur_c, td):
                solved_by = "Tier_B"

        b_dw = cur_r.get("dw", 9999) if cur_r.get("ok") else 9999

        # Stage 3: Adaptive Multi-Restart STABS-Hotspot Hill-Climbing
        if solved_by is None and cur_r.get("ok") and hc_iters > 0:
            rhc = run_adaptive_hillclimb(
                cur_c, vma, size, sec, cur_prof,
                hotspot_lines=hotspots, rodata_vma=ro_vma, rodata_size=ro_sz,
                max_iters=hc_iters, restarts=restarts, jobs=jobs,
                time_limit_s=hc_time, allow_l30=allow_l30, clean_first=True,
                seed=seed, tmp_dir=td,
            )
            compiles += rhc["compiles"]
            trace["HC"] = rhc["trace"]
            if rhc["matched"] or ta._score_res(rhc["eval"]) < ta._score_res(cur_r):
                cur_c, cur_r = rhc["code"], rhc["eval"]
            _track(rhc["code"], cur_prof, rhc["eval"])
            if rhc["matched"]:
                solved_by = "HillClimb"

            # Final white-box Tier B polish if hill-climbing dropped into endgame (dw 1..12)
            if solved_by is None and cur_r.get("ok") and 1 <= cur_r.get("dw", 9999) <= 12 and cur_r["dw"] < b_dw:
                rb2 = tb.run_tier_b(
                    cur_c, vma, size, sec, cur_prof,
                    rodata_vma=ro_vma, rodata_size=ro_sz,
                    max_rounds=2, jobs=jobs, time_limit_s=4.0, tmp_dir=td,
                )
                compiles += rb2["compiles"]
                trace["B"].extend(["postHC:" + x for x in rb2["trace"]])
                if rb2.get("hotspot_lines"):
                    hotspots = rb2["hotspot_lines"]
                if ta._score_res(rb2["eval"]) <= ta._score_res(cur_r):
                    cur_c, cur_r = rb2["code"], rb2["eval"]
                _track(rb2["code"], cur_prof, rb2["eval"])
                if rb2["matched"] and solver.verify_hygiene_code(cur_c, td):
                    solved_by = "HillClimb+B"

        # Restore best exact-dw candidate on unmatched results
        if solved_by is None and _dw_key(best_dw_r) < _dw_key(cur_r):
            cur_c, cur_prof, cur_r = best_dw_c, best_dw_prof, best_dw_r

        hyg_ok = solver.verify_hygiene_code(cur_c, td) if solved_by else None
        uses_l30 = ("<< 1) & 1U" in cur_c) or ("_p0 =" in cur_c)
        return {
            "name": fn_name,
            "vma": f"0x{vma:08x}",
            "size": size,
            "section": sec,
            "profile": cur_prof,
            "matched": bool(solved_by and hyg_ok),
            "solved_by": solved_by,
            "hygiene_ok": hyg_ok,
            "uses_l30": uses_l30,
            "init_dw": init_dw,
            "after_a_dw": a_dw,
            "after_b_dw": b_dw,
            "final_dw": cur_r.get("dw", 9999) if cur_r.get("ok") else 9999,
            "final_op_dw": cur_r.get("op_dw", 9999) if cur_r.get("ok") else 9999,
            "final_szd": cur_r.get("size_diff", 9999) if cur_r.get("ok") else 9999,
            "rodata_ok": cur_r.get("rodata_ok", False) if cur_r.get("ok") else False,
            "hotspot_lines": hotspots[:20],
            "compiles": compiles,
            "elapsed_s": round(time.time() - t0, 2),
            "trace": trace,
            "code": cur_c,
        }


# ---------------------------------------------------------------------------
# Queue Loaders (group m2c / WIP pack / JSON manifest / single C file)
# ---------------------------------------------------------------------------
def load_queue(args) -> list:
    items = []
    seen = set()

    def _add(it):
        k = (it["section"], (it["vma"] if isinstance(it["vma"], str) else f"0x{it['vma']:08x}").lower())
        if k in seen:
            return
        if args.min_size and it["size"] < args.min_size:
            return
        if args.max_size and it["size"] > args.max_size:
            return
        seen.add(k)
        items.append(it)

    if args.input:
        _add({
            "name": args.name,
            "vma": args.vma,
            "size": args.size,
            "section": args.sec,
            "profile": args.profile,
            "code": open(args.input).read(),
        })
    elif args.manifest:
        raw = json.load(open(args.manifest))
        rows = raw.get("items", raw.get("near_misses", raw)) if isinstance(raw, dict) else raw
        for r in rows:
            code = r.get("code")
            if not code and r.get("c_path") and os.path.exists(r["c_path"]):
                code = open(r["c_path"]).read()
            if not code:
                continue
            _add({
                "name": r["name"],
                "vma": r["vma"],
                "size": int(r["size"]),
                "section": r["section"],
                "profile": r.get("profile"),
                "code": code,
            })
    elif args.wip_pack:
        for p in sorted(glob.glob(args.wip_pack)):
            rows = json.load(open(p))
            if not isinstance(rows, list):
                continue
            for r in rows:
                if not isinstance(r, dict) or not r.get("wip"):
                    continue
                if args.max_dw is not None and r.get("best_dw", 999) > args.max_dw:
                    continue
                wp = r["wip"]
                if not os.path.exists(wp):
                    wp = os.path.join(str(bo.DECOMP_DIR), wp)
                if not os.path.exists(wp):
                    continue
                _add({
                    "name": r["name"],
                    "vma": r["vma"],
                    "size": int(r["size"]),
                    "section": r["section"],
                    "profile": r.get("profile"),
                    "code": open(wp).read(),
                })
    elif args.group:
        groups = [args.group] if args.group != "all" else sorted(
            os.path.basename(d)[4:] for d in glob.glob(str(bo.DECOMP_DIR / "build" / "m2c_*")) if os.path.isdir(d)
        )
        for g in groups:
            d = bo.DECOMP_DIR / "build" / f"m2c_{g}"
            for fn in ("m2c_synthesized.json", "near_misses.json"):
                p = d / fn
                if not p.exists():
                    continue
                data = json.load(open(p))
                rows = data.values() if isinstance(data, dict) else data
                for r in rows:
                    if not isinstance(r, dict) or not r.get("standalone_c"):
                        continue
                    if args.max_dw is not None and r.get("dw", 999) > args.max_dw:
                        continue
                    _add({
                        "name": r.get("name") or r.get("func") or f"func_{int(r['vma'], 0):08x}",
                        "vma": r["vma"],
                        "size": int(r["size"]),
                        "section": r["section"],
                        "profile": args.profile,
                        "code": r["standalone_c"],
                    })

    items.sort(key=lambda x: (x["size"], x["name"]))
    if args.limit and args.limit > 0:
        items = items[: args.limit]
    return items


def main():
    ap = argparse.ArgumentParser(description="Automated Zero-LLM First-Pass Hill-Climbing Batch Runner")
    src_g = ap.add_mutually_exclusive_group(required=True)
    src_g.add_argument("--group", help="m2c overlay/segment group (e.g. ovl22, ovl01, or 'all')")
    src_g.add_argument("--wip-pack", help="WIP pack JSON path or glob (e.g. decomp/build/hard_h1_packs/*.json)")
    src_g.add_argument("--manifest", help="Custom JSON queue manifest (e.g. near_misses_queue.json)")
    src_g.add_argument("--input", help="Single input C file (requires --vma, --size, --sec, --name)")

    ap.add_argument("--vma", default=None)
    ap.add_argument("--size", type=int, default=None)
    ap.add_argument("--sec", default=None)
    ap.add_argument("--name", default=None)
    ap.add_argument("--profile", default=None)

    ap.add_argument("--min-size", type=int, default=0)
    ap.add_argument("--max-size", type=int, default=0, help="0 = unlimited")
    ap.add_argument("--max-dw", type=int, default=None, help="Filter input queue to init dw <= N")
    ap.add_argument("--limit", type=int, default=0, help="Process at most N functions (0 = all)")
    ap.add_argument("--near-miss-dw", type=int, default=20, help="Export unmatched functions with dw <= N to near_misses_queue.json")

    ap.add_argument("--hc-iters", type=int, default=45, help="Max adaptive hill-climbing iterations per function")
    ap.add_argument("--hc-time", type=float, default=12.0, help="Hill-climb time budget per function (s)")
    ap.add_argument("--restarts", type=int, default=2, help="Number of hill-climb restarts (clean-first)")
    ap.add_argument("--jobs", type=int, default=4, help="Compile worker threads per function")
    ap.add_argument("--no-l30", action="store_true", help="Forbid Lever 30 dead blocks")
    ap.add_argument("--skip-tier-a", action="store_true", help="Skip Tier A (use for WIP packs)")
    ap.add_argument("--seed", type=int, default=1337)
    ap.add_argument("--out-dir", required=True, help="Output directory for matched/, near_misses/, summary.json")
    args = ap.parse_args()

    if args.input and not (args.vma and args.size and args.sec and args.name):
        ap.error("--input requires --vma, --size, --sec, and --name")

    queue = load_queue(args)
    if not queue:
        print("No functions matched queue filters.", file=sys.stderr)
        sys.exit(1)

    os.makedirs(os.path.join(args.out_dir, "matched"), exist_ok=True)
    os.makedirs(os.path.join(args.out_dir, "near_misses"), exist_ok=True)

    skip_a = args.skip_tier_a or bool(args.wip_pack)
    t_all = time.time()
    print(f"=== First-Pass Hill-Climb: N={len(queue)}, hc_iters={args.hc_iters}, hc_time={args.hc_time}s, restarts={args.restarts}, jobs={args.jobs}, skip_A={skip_a} ===", flush=True)

    results = []
    near_miss_queue = []
    n_matched = 0
    matched_bytes = 0
    total_bytes = sum(x["size"] for x in queue)

    for idx, it in enumerate(queue, 1):
        res = first_pass_one(
            it,
            hc_iters=args.hc_iters,
            hc_time=args.hc_time,
            restarts=args.restarts,
            jobs=args.jobs,
            allow_l30=not args.no_l30,
            skip_tier_a=skip_a,
            seed=args.seed + idx,
        )
        code = res.pop("code")
        results.append(res)

        if res["matched"]:
            n_matched += 1
            matched_bytes += res["size"]
            mp = os.path.join(args.out_dir, "matched", f"{res['name']}.c")
            with open(mp, "w") as f:
                f.write(code)
            res["out_path"] = mp
            status = f"MATCH({res['solved_by']})" + (" [L30]" if res["uses_l30"] else "")
        else:
            status = f"dw={res['final_dw']} szd={res['final_szd']:+d}"
            if res["final_dw"] <= args.near_miss_dw and res["final_szd"] <= 12:
                np = os.path.join(args.out_dir, "near_misses", f"{res['name']}.c")
                with open(np, "w") as f:
                    f.write(code)
                res["out_path"] = np
                near_miss_queue.append({
                    "name": res["name"],
                    "vma": res["vma"],
                    "size": res["size"],
                    "section": res["section"],
                    "profile": res["profile"],
                    "dw": res["final_dw"],
                    "op_dw": res["final_op_dw"],
                    "size_diff": res["final_szd"],
                    "hotspot_lines": res["hotspot_lines"],
                    "c_path": np,
                })

        print(
            f"[{idx:3d}/{len(queue):3d}] {res['name']:18s} ({res['size']:4d}B) | "
            f"dw {res['init_dw']:3d} -> A:{res['after_a_dw']:3d} -> B:{res['after_b_dw']:3d} -> {status:20s} | "
            f"{res['compiles']:4d}c {res['elapsed_s']:5.2f}s",
            flush=True,
        )

    # Sort near-misses by easiest permuter targets first (`size_diff`, `dw`, `size`)
    near_miss_queue.sort(key=lambda x: (x["size_diff"], x["dw"], x["size"]))
    nm_path = os.path.join(args.out_dir, "near_misses_queue.json")
    with open(nm_path, "w") as f:
        json.dump({"count": len(near_miss_queue), "items": near_miss_queue}, f, indent=2)

    summary = {
        "total": len(queue),
        "matched": n_matched,
        "match_rate_pct": round(100.0 * n_matched / len(queue), 2),
        "matched_bytes": matched_bytes,
        "total_bytes": total_bytes,
        "near_misses_exported": len(near_miss_queue),
        "near_misses_queue": nm_path,
        "elapsed_s": round(time.time() - t_all, 2),
        "results": results,
    }
    sum_path = os.path.join(args.out_dir, "summary.json")
    with open(sum_path, "w") as f:
        json.dump(summary, f, indent=2)

    print(
        f"\n=== First-Pass Complete: {n_matched}/{len(queue)} matched ({summary['match_rate_pct']}%, "
        f"{matched_bytes:,}/{total_bytes:,} B) | {len(near_miss_queue)} near-misses queued -> {nm_path} ({summary['elapsed_s']}s) ==="
    )


if __name__ == "__main__":
    main()
