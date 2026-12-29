#!/usr/bin/env python3
"""benchmark.py — Zero-Peeking Stratified Trial Harness & Ground-Truth Comparator.

Evaluates `tools/algo_matcher/solver.py` on unseen RE2 functions that originally required
LLM subagents (Waves 1..14 + Hard H1..H4), strictly starting from either:
  - Mode `m2c`: the original `m2c` baseline (`decomp/build/m2c_*/`) — tests full end-to-end
    zero-LLM algorithmic matching!
  - Mode `wip`: the saved pre-Hard WIP (`decomp/build/hard_h*_packs/`) — tests the hybrid
    workflow where an LLM writes an initial draft and the algorithmic endgame polishes dw->0!

After running with ZERO peeking at `decomp/src/matching/`, compares every algorithmic result
side-by-side against the repo's already-matched ground-truth C:
  - Exact `dw=0` solve rate (verified with `asm_hygiene_check.py --strict` + `.rodata` check)
  - Solve breakdown by tier (Tier A vs Tier B vs Tier C)
  - Near-miss (`dw <= 4`) rate & average `dw` reduction
  - Cleanliness comparison: did algorithmic match avoid Lever 30 hacks vs LLM-matched C?
  - Profile agreement vs `config/tu_map.json`
  - Wall-clock speed & compiles/sec
"""
import argparse
import glob
import json
import os
import random
import re
import sys
import time
from collections import Counter, defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)

import binary_oracle as bo
import solver


def load_m2c_baselines() -> dict:
    out = {}
    for d in sorted(glob.glob(str(bo.DECOMP_DIR / "build" / "m2c_*"))):
        if not os.path.isdir(d):
            continue
        for fn in ("m2c_synthesized.json", "near_misses.json"):
            p = os.path.join(d, fn)
            if not os.path.exists(p):
                continue
            try:
                data = json.load(open(p))
            except Exception:
                continue
            items = data.values() if isinstance(data, dict) else data
            for it in items:
                if isinstance(it, dict) and it.get("vma") and it.get("section") and it.get("standalone_c"):
                    out.setdefault((it["section"], it["vma"].lower()), it)
    return out


def load_tu_map() -> dict:
    tm = json.loads((bo.DECOMP_DIR / "config" / "tu_map.json").read_text())["tus"]
    by_key = {}
    for t in tm:
        by_key[(t["section"], t["text_vma"].lower())] = t
    return by_key


def _classify_tu_tier(tid: str) -> str:
    sub = tid.split("/")[1] if "/" in tid else tid
    if sub.startswith("w") and "_" in sub:
        w = int(sub.split("_")[0][1:])
        if w <= 6: return "w1_6"
        if w <= 12: return "w7_12"
        return "w13_14"
    if sub.startswith("hard_h"):
        return "hard"
    return "other"


def _analyze_ground_truth(tu: dict) -> dict:
    """Post-hoc ONLY comparison against repo's already-matched C (never exposed to solver!)."""
    cpath = bo.DECOMP_DIR / "src" / "matching" / (tu["id"] + ".c")
    if not cpath.exists():
        return {"exists": False}
    txt = cpath.read_text(errors="ignore")
    return {
        "exists": True,
        "gt_profile": tu.get("profile"),
        "gt_lines": len(txt.splitlines()),
        "gt_uses_l30": bool(re.search(r"<<\s*1\s*\)\s*&\s*1", txt)),
        "gt_uses_l13": bool(re.search(r"\bdo\s*\{[^}]*\}\s*while\s*\(\s*0\s*\)", txt)),
        "gt_uses_struct": bool(re.search(r"\btypedef\s+struct\b", txt)),
        "gt_uses_switch": "switch (" in txt or "switch(" in txt,
        "gt_path": str(cpath),
    }


def build_m2c_sample(n_w1_6: int, n_w7_12: int, n_w13_14: int, n_hard: int, seed: int) -> list:
    tu_map = load_tu_map()
    m2c = load_m2c_baselines()
    buckets = defaultdict(list)
    for k, tu in tu_map.items():
        tier = _classify_tu_tier(tu["id"])
        if tier == "other":
            continue
        if k not in m2c:
            continue
        buckets[tier].append((tier, tu, m2c[k]))

    rng = random.Random(seed)
    sample = []
    for tier, want in [("w1_6", n_w1_6), ("w7_12", n_w7_12), ("w13_14", n_w13_14), ("hard", n_hard)]:
        pool = sorted(buckets[tier], key=lambda x: x[1]["id"])
        rng.shuffle(pool)
        for item in pool[:want]:
            sample.append(item)
    return sample


def build_wip_sample(n_wip: int, max_init_dw: int, seed: int) -> list:
    """Collect pre-Hard WIPs from hard_h1..h3 packs for functions that were later matched in tu_map."""
    tu_map = load_tu_map()
    pool = []
    seen = set()
    for p in sorted(glob.glob(str(bo.DECOMP_DIR / "build" / "hard_h*_packs" / "*pack*.json"))):
        try:
            items = json.load(open(p))
        except Exception:
            continue
        if not isinstance(items, list):
            continue
        for it in items:
            if not isinstance(it, dict):
                continue
            vma = (it.get("vma") or "").lower()
            sec = it.get("section")
            wip_rel = it.get("wip")
            bdw = it.get("best_dw")
            if not (vma and sec and wip_rel):
                continue
            if (sec, vma) not in tu_map or (sec, vma) in seen:
                continue
            if isinstance(bdw, int) and bdw > max_init_dw:
                continue
            wip_abs = bo.DECOMP_DIR / wip_rel
            if not wip_abs.exists():
                continue
            seen.add((sec, vma))
            pool.append(("hard_wip", tu_map[(sec, vma)], {"standalone_c": wip_abs.read_text(errors="ignore"), "dw": bdw, "wip_path": str(wip_abs), "note": it.get("note", "")}))

    rng = random.Random(seed)
    pool.sort(key=lambda x: x[1]["id"])
    rng.shuffle(pool)
    return pool[:n_wip]


def run_benchmark(args):
    t_all = time.time()
    if args.mode == "m2c":
        sample = build_m2c_sample(args.n_w1_6, args.n_w7_12, args.n_w13_14, args.n_hard, args.seed)
    else:
        sample = build_wip_sample(args.n_wip, args.max_wip_dw, args.seed)

    print(f"=== Running Zero-Peeking Trial: mode={args.mode}, N={len(sample)}, tier_c_iters={args.tier_c_iters}, tier_c_time={args.tier_c_time}s, jobs={args.jobs} ===", flush=True)

    results = []
    by_tier = defaultdict(list)

    for idx, (tier, tu, base) in enumerate(sample, 1):
        vma = int(tu["text_vma"], 0)
        size = tu["text_size"]
        sec = tu["section"]
        fn_name = tu["id"].split("/")[-1]
        # Zero-peeking: do NOT pass ground-truth profile or ground-truth rodata from tu_map!
        res = solver.solve_function(
            base["standalone_c"],
            vma=vma, size=size, sec=sec, fn_name=fn_name,
            profile=None,
            tier_b_rounds=args.tier_b_rounds,
            tier_c_iters=args.tier_c_iters,
            tier_c_time=args.tier_c_time,
            jobs=args.jobs,
            allow_l30=not args.no_l30,
            skip_tier_a=(args.mode == "wip"),
            seed=args.seed + idx,
        )
        # Post-hoc comparison against ground-truth matched C
        gt = _analyze_ground_truth(tu)
        rec = {k: v for k, v in res.items() if k != "code"}
        rec["tier"] = tier
        rec["tu_id"] = tu["id"]
        rec["gt"] = gt
        if args.out_dir and res["matched"]:
            out_p = os.path.join(args.out_dir, tier, f"{fn_name}.c")
            os.makedirs(os.path.dirname(out_p), exist_ok=True)
            with open(out_p, "w") as f:
                f.write(res["code"])
            rec["saved_c"] = out_p
        results.append(rec)
        by_tier[tier].append(rec)

        status = f"MATCH({res['solved_by']})" if res["matched"] else f"dw={res['final_dw']}"
        l30_cmp = ""
        if res["matched"] and gt.get("exists"):
            if gt["gt_uses_l30"] and not res["uses_l30"]:
                l30_cmp = " [CLEANER-than-LLM: no L30!]"
            elif res["uses_l30"] and not gt["gt_uses_l30"]:
                l30_cmp = " [used L30]"
        print(
            f"[{idx:3d}/{len(sample):3d}] {tier:8s} {fn_name:18s} ({size:4d}B) | "
            f"dw {res['init_dw']:4d} -> A:{res['after_a_dw']:4d} -> B:{res['after_b_dw']:4d} -> {status:14s} | "
            f"{res['compiles']:3d}c {res['elapsed_s']:5.2f}s{l30_cmp}",
            flush=True,
        )

    # Aggregate summary table
    tot_n = len(results)
    tot_m = sum(1 for r in results if r["matched"])
    tot_b = sum(r["size"] for r in results)
    tot_mb = sum(r["size"] for r in results if r["matched"])
    tot_near = sum(1 for r in results if not r["matched"] and r["final_dw"] <= 4 and r["final_szd"] == 0)
    tot_c = sum(r["compiles"] for r in results)
    elapsed = time.time() - t_all

    print("\n================ BENCHMARK SUMMARY ================")
    print(f"Mode: {args.mode} | Total: {tot_m}/{tot_n} matched ({100.0*tot_m/max(1,tot_n):.1f}%) | Bytes: {tot_mb:,d}/{tot_b:,d} B ({100.0*tot_mb/max(1,tot_b):.1f}%)")
    print(f"Near-misses (unmatched, szd=0, dw<=4): {tot_near} | Total compiles: {tot_c:,d} in {elapsed:.1f}s ({tot_c/max(0.1,elapsed):.1f} compiles/s)")

    by_solver = Counter(r["solved_by"] for r in results if r["matched"])
    print("Solved by tier:", dict(by_solver))

    print("\nPer-Tier Breakdown:")
    for tier in sorted(by_tier):
        rs = by_tier[tier]
        nm = sum(1 for r in rs if r["matched"])
        nb = sum(r["size"] for r in rs)
        nmb = sum(r["size"] for r in rs if r["matched"])
        avg_init = sum(min(r["init_dw"], 500) for r in rs) / max(1, len(rs))
        avg_fin = sum(min(r["final_dw"], 500) for r in rs) / max(1, len(rs))
        clean_wins = sum(1 for r in rs if r["matched"] and r["gt"].get("gt_uses_l30") and not r["uses_l30"])
        l30_wins = sum(1 for r in rs if r["matched"] and r["uses_l30"])
        print(
            f"  {tier:10s}: {nm:3d}/{len(rs):3d} ({100.0*nm/max(1,len(rs)):5.1f}%) | "
            f"bytes {nmb:7,d}/{nb:7,d} ({100.0*nmb/max(1,nb):5.1f}%) | "
            f"avg_dw {avg_init:5.1f} -> {avg_fin:5.1f} | L30_used={l30_wins}, cleaner_than_LLM={clean_wins}"
        )

    # Profile match rate & hygiene
    prof_same = sum(1 for r in results if r["matched"] and r["profile"] == r["gt"].get("gt_profile"))
    hyg_pass = sum(1 for r in results if r["matched"] and r["hygiene_ok"])
    print(f"\nGround-Truth Comparison (of {tot_m} algorithmic matches):")
    print(f"  Strict Pure-C hygiene PASS : {hyg_pass}/{tot_m}")
    print(f"  Exact profile match w/ repo: {prof_same}/{tot_m}")

    if args.json_out:
        os.makedirs(os.path.dirname(os.path.abspath(args.json_out)), exist_ok=True)
        with open(args.json_out, "w") as f:
            json.dump({"mode": args.mode, "elapsed_s": round(elapsed, 2), "results": results}, f, indent=2)
        print(f"Saved detailed JSON report to {args.json_out}")


def main():
    ap = argparse.ArgumentParser(description="Zero-Peeking Trial Benchmark for algo_matcher")
    ap.add_argument("--mode", choices=("m2c", "wip"), default="m2c")
    ap.add_argument("--n-w1-6", type=int, default=20)
    ap.add_argument("--n-w7-12", type=int, default=20)
    ap.add_argument("--n-w13-14", type=int, default=10)
    ap.add_argument("--n-hard", type=int, default=10)
    ap.add_argument("--n-wip", type=int, default=30)
    ap.add_argument("--max-wip-dw", type=int, default=25)
    ap.add_argument("--tier-b-rounds", type=int, default=3)
    ap.add_argument("--tier-c-iters", type=int, default=40)
    ap.add_argument("--tier-c-time", type=float, default=12.0)
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--no-l30", action="store_true")
    ap.add_argument("--seed", type=int, default=42)
    ap.add_argument("--out-dir", default=None, help="Directory to save matched C files from trial")
    ap.add_argument("--json-out", default=None, help="Path to write full JSON trial log")
    args = ap.parse_args()
    run_benchmark(args)


if __name__ == "__main__":
    main()
