#!/usr/bin/env python3
"""solver.py — Unified Zero-LLM Algorithmic C Matching Pipeline (Tier A -> Tier B -> Tier C).

Usage (single function):
  python3 tools/algo_matcher/solver.py \\
    --input <m2c_or_wip.c> --vma 0x80035c9c --size 288 --sec .ovl01.text1 \\
    --name func_80035c9c [--profile gcc281_o2_asn64] [--out matched.c] \\
    [--tier-c-iters 45] [--tier-c-time 15] [--jobs 6] [--no-l30]

Strict Zero-Peeking Guarantee:
  Reads ONLY the input C file, retail binary segments, and config/{functions,segments}.json.
  Never accesses decomp/src/matching/ or ground-truth matched code.
  Every dw=0 result is verified with `decomp/tools/asm_hygiene_check.py --strict` (`FAIL=0`).
"""
import argparse
import json
import os
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)

import binary_oracle as bo
import tier_a_frontend as ta
import tier_b_whitebox as tb
import tier_c_hotspot_search as tc


def verify_hygiene_code(code: str, tmp_dir: str) -> bool:
    cp = os.path.join(tmp_dir, "hyg_check.c")
    with open(cp, "w") as f:
        f.write(code)
    r = subprocess.run(
        ["python3", str(bo.DECOMP_TOOLS / "asm_hygiene_check.py"), "--strict", cp],
        capture_output=True,
        text=True,
    )
    return r.returncode == 0


def solve_function(
    base_c: str,
    vma: int,
    size: int,
    sec: str,
    fn_name: str,
    profile: str = None,
    rodata_vma: int = None,
    rodata_size: int = None,
    tier_b_rounds: int = 3,
    tier_c_iters: int = 45,
    tier_c_time: float = 15.0,
    jobs: int = 6,
    allow_l30: bool = True,
    skip_tier_a: bool = False,
    seed: int = 1337,
) -> dict:
    """Run Tier A -> Tier B -> Tier C end-to-end and return full result + telemetry."""
    t0 = time.time()
    with tempfile.TemporaryDirectory(prefix=f"algomatch_{fn_name}_") as td:
        # Initial baseline score
        group = bo.group_from_section(sec)
        words = bo.get_retail_words(vma, size, sec)
        fp = bo.fingerprint_profiles(words, sec)
        init_prof = profile or fp["profiles"][0]
        init_cp = os.path.join(td, "init.c")
        init_op = os.path.join(td, "init.o")
        with open(init_cp, "w") as f:
            f.write(base_c)
        init_r = bo.eval_candidate_zero_peek(
            vma, size, init_cp, init_op, init_prof, sec,
            rodata_vma=rodata_vma, rodata_size=rodata_size,
            compute_aligned=True, check_hygiene=False,
        )
        init_dw = init_r.get("dw", 9999) if init_r.get("ok") else 9999
        init_szd = init_r.get("size_diff", 9999) if init_r.get("ok") else 9999

        total_compiles = 1
        solved_by = None
        cur_c = base_c
        cur_prof = init_prof
        cur_r = init_r
        cur_ro_vma = rodata_vma
        cur_ro_sz = rodata_size
        trace = {"A": [], "B": [], "C": []}

        # Exact-dw safeguard: track best raw `(size_diff + ro_pen*4, dw, op_dw)` across all stages
        # so an unmatched run NEVER regresses exact `dw` vs `init_dw` due to aligned_dw drift!
        def _dw_key(r):
            if not r or not r.get("ok"):
                return (10**9, 10**9, 10**9)
            rp = 0 if r.get("rodata_ok", True) else 100
            return (r["size_diff"] + rp * 4, r["dw"], r["op_dw"])

        best_dw_c, best_dw_prof, best_dw_r = cur_c, cur_prof, cur_r

        def _track_dw(code, prof, r):
            nonlocal best_dw_c, best_dw_prof, best_dw_r
            if _dw_key(r) < _dw_key(best_dw_r):
                best_dw_c, best_dw_prof, best_dw_r = code, prof, r

        # Already matched out of the box?
        if ta._is_win(cur_r) and verify_hygiene_code(cur_c, td):
            solved_by = "already_0"

        # ---------------- Tier A: Deterministic Frontend Passes ----------------
        if solved_by is None and not skip_tier_a:
            ra = ta.run_tier_a(
                base_c, vma, size, sec, fn_name,
                profile=profile, rodata_vma=rodata_vma, rodata_size=rodata_size,
                tmp_dir=td,
            )
            total_compiles += ra["compiles"]
            trace["A"] = ra["trace"]
            if ta._score_res(ra["eval"]) <= ta._score_res(cur_r):
                cur_c = ra["code"]
                cur_prof = ra["profile"]
                cur_r = ra["eval"]
            _track_dw(ra["code"], ra["profile"], ra["eval"])
            if ra["matched"] and verify_hygiene_code(cur_c, td):
                solved_by = "Tier_A"

        a_dw = cur_r.get("dw", 9999) if cur_r.get("ok") else 9999

        # ---------------- Tier B: White-Box GCC RTL / STABS Analytical Solver ----------------
        hotspots = []
        if solved_by is None and cur_r.get("ok"):
            # First run Tier B without Lever 30 if clean fixes suffice? B4 runs last in each round,
            # and if allow_l30 is False we skip B4 via filtering in Tier B.
            rb = tb.run_tier_b(
                cur_c, vma, size, sec, cur_prof,
                rodata_vma=cur_ro_vma, rodata_size=cur_ro_sz,
                max_rounds=tier_b_rounds, jobs=jobs, time_limit_s=min(10.0, tier_c_time), tmp_dir=td,
            )
            total_compiles += rb["compiles"]
            trace["B"] = rb["trace"]
            hotspots = rb.get("hotspot_lines", [])
            if ta._score_res(rb["eval"]) <= ta._score_res(cur_r):
                cur_c = rb["code"]
                cur_r = rb["eval"]
            _track_dw(rb["code"], cur_prof, rb["eval"])
            if rb["matched"] and verify_hygiene_code(cur_c, td):
                solved_by = "Tier_B"

        b_dw = cur_r.get("dw", 9999) if cur_r.get("ok") else 9999

        # ---------------- Tier C: STABS-Hotspot-Scoped Parallel Beam Search ----------------
        if solved_by is None and cur_r.get("ok") and tier_c_iters > 0:
            rc = tc.run_tier_c(
                cur_c, vma, size, sec, cur_prof,
                hotspot_lines=hotspots,
                rodata_vma=cur_ro_vma, rodata_size=cur_ro_sz,
                max_iters=tier_c_iters, beam_width=4, jobs=jobs,
                time_limit_s=tier_c_time, seed=seed,
                allow_l30=allow_l30, tmp_dir=td,
            )
            total_compiles += rc["compiles"]
            trace["C"] = rc["trace"]
            if rc["matched"] or ta._score_res(rc["eval"]) < ta._score_res(cur_r):
                cur_c = rc["code"]
                cur_r = rc["eval"]
            _track_dw(rc["code"], cur_prof, rc["eval"])
            if rc["matched"]:
                solved_by = "Tier_C"

            # One final white-box B polish round if Tier C dropped dw significantly into endgame (1..12)
            if solved_by is None and cur_r.get("ok") and 1 <= cur_r.get("dw", 9999) <= 12 and cur_r.get("dw", 9999) < b_dw:
                rb2 = tb.run_tier_b(
                    cur_c, vma, size, sec, cur_prof,
                    rodata_vma=cur_ro_vma, rodata_size=cur_ro_sz,
                    max_rounds=2, jobs=jobs, time_limit_s=5.0, tmp_dir=td,
                )
                total_compiles += rb2["compiles"]
                trace["B"].extend(["postC:" + x for x in rb2["trace"]])
                if rb2.get("hotspot_lines"):
                    hotspots = rb2["hotspot_lines"]
                if ta._score_res(rb2["eval"]) <= ta._score_res(cur_r):
                    cur_c = rb2["code"]
                    cur_r = rb2["eval"]
                _track_dw(rb2["code"], cur_prof, rb2["eval"])
                if rb2["matched"] and verify_hygiene_code(cur_c, td):
                    solved_by = "Tier_C+B"

            # Restore best exact-dw candidate before permuter fallback if aligned_dw drifted raw dw up!
            if solved_by is None and _dw_key(best_dw_r) < _dw_key(cur_r):
                cur_c, cur_prof, cur_r = best_dw_c, best_dw_prof, best_dw_r

            # Automatic STABS-hotspot-scoped decomp-permuter AST randomizer fallback on tight near-misses
            if solved_by is None and cur_r.get("ok") and 1 <= cur_r.get("dw", 9999) <= 12 and cur_r.get("size_diff", 99) <= 8:
                perm_budget = min(14, max(10, int(tier_c_time) + 4)) if (cur_r.get("dw", 99) <= 4 and cur_r.get("size_diff", 99) == 0) else min(10, max(6, int(tier_c_time)))
                dp = tc.run_decomp_permuter_fallback(
                    cur_c, vma, size, sec, fn_name, cur_prof,
                    rodata_vma=cur_ro_vma, rodata_size=cur_ro_sz,
                    hotspot_lines=hotspots,
                    timeout_s=perm_budget,
                    jobs=jobs, tmp_dir=td,
                )
                if dp.get("matched") and dp.get("eval"):
                    cur_c = dp["code"]
                    cur_r = dp["eval"]
                    solved_by = "Tier_C_perm"
                    trace["C"].append(f"decomp-permuter:MATCH dw=0 ({dp['elapsed_s']}s)")
                elif dp.get("eval") and _dw_key(dp["eval"]) < _dw_key(cur_r):
                    # Partial permuter progress -> run one fast white-box Tier B polish round (`Tier_C_perm+B`)!
                    cur_c = dp["code"]
                    cur_r = dp["eval"]
                    _track_dw(cur_c, cur_prof, cur_r)
                    trace["C"].append(f"decomp-permuter:improved->dw={cur_r['dw']} ({dp['elapsed_s']}s)")
                    rb3 = tb.run_tier_b(
                        cur_c, vma, size, sec, cur_prof,
                        rodata_vma=cur_ro_vma, rodata_size=cur_ro_sz,
                        max_rounds=2, jobs=jobs, time_limit_s=4.0, tmp_dir=td,
                    )
                    total_compiles += rb3["compiles"]
                    trace["B"].extend(["postPerm:" + x for x in rb3["trace"]])
                    if ta._score_res(rb3["eval"]) <= ta._score_res(cur_r):
                        cur_c = rb3["code"]
                        cur_r = rb3["eval"]
                    _track_dw(rb3["code"], cur_prof, rb3["eval"])
                    if rb3["matched"] and verify_hygiene_code(cur_c, td):
                        solved_by = "Tier_C_perm+B"

        # Final exact-dw safeguard on unmatched results
        if solved_by is None and _dw_key(best_dw_r) < _dw_key(cur_r):
            cur_c, cur_prof, cur_r = best_dw_c, best_dw_prof, best_dw_r

        final_dw = cur_r.get("dw", 9999) if cur_r.get("ok") else 9999
        final_op_dw = cur_r.get("op_dw", 9999) if cur_r.get("ok") else 9999
        final_al_dw = cur_r.get("aligned_dw", 9999) if cur_r.get("ok") else 9999
        final_szd = cur_r.get("size_diff", 9999) if cur_r.get("ok") else 9999
        hygiene_ok = verify_hygiene_code(cur_c, td) if solved_by else None
        uses_l30 = ("<< 1) & 1U" in cur_c) or ("_p0 =" in cur_c)

        return {
            "name": fn_name,
            "vma": f"0x{vma:08x}",
            "size": size,
            "section": sec,
            "matched": bool(solved_by and hygiene_ok),
            "solved_by": solved_by,
            "profile": cur_prof,
            "hygiene_ok": hygiene_ok,
            "uses_l30": uses_l30,
            "init_dw": init_dw,
            "init_szd": init_szd,
            "after_a_dw": a_dw,
            "after_b_dw": b_dw,
            "final_dw": final_dw,
            "final_op_dw": final_op_dw,
            "final_al_dw": final_al_dw,
            "final_szd": final_szd,
            "rodata_ok": cur_r.get("rodata_ok", False) if cur_r.get("ok") else False,
            "rodata_len": cur_r.get("rodata_len", 0) if cur_r.get("ok") else 0,
            "compiles": total_compiles,
            "elapsed_s": round(time.time() - t0, 2),
            "trace": trace,
            "code": cur_c,
        }


def main():
    ap = argparse.ArgumentParser(description="Zero-LLM Algorithmic C Matcher (Tier A -> B -> C)")
    ap.add_argument("--input", required=True, help="Starting m2c or WIP C file")
    ap.add_argument("--vma", required=True, help="Target function VMA (hex)")
    ap.add_argument("--size", type=int, required=True, help="Target function size in bytes")
    ap.add_argument("--sec", required=True, help="Target ELF section (e.g. .ovl01.text1)")
    ap.add_argument("--name", required=True, help="Function symbol name")
    ap.add_argument("--profile", default=None, help="Optional explicit compiler profile")
    ap.add_argument("--rodata-vma", default=None, help="Optional retail .rodata VMA (hex)")
    ap.add_argument("--rodata-size", type=int, default=None, help="Optional retail .rodata byte size")
    ap.add_argument("--tier-b-rounds", type=int, default=3)
    ap.add_argument("--tier-c-iters", type=int, default=45)
    ap.add_argument("--tier-c-time", type=float, default=15.0)
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--no-l30", action="store_true", help="Disable Lever 30 dead blocks")
    ap.add_argument("--skip-tier-a", action="store_true", help="Skip Tier A (for WIP endgame polish)")
    ap.add_argument("--seed", type=int, default=1337)
    ap.add_argument("--out", default=None, help="Path to write best/matched C output")
    ap.add_argument("--json-out", default=None, help="Path to write telemetry JSON")
    args = ap.parse_args()

    base_c = open(args.input).read()
    res = solve_function(
        base_c,
        vma=int(args.vma, 0),
        size=args.size,
        sec=args.sec,
        fn_name=args.name,
        profile=args.profile,
        rodata_vma=int(args.rodata_vma, 0) if args.rodata_vma else None,
        rodata_size=args.rodata_size,
        tier_b_rounds=args.tier_b_rounds,
        tier_c_iters=args.tier_c_iters,
        tier_c_time=args.tier_c_time,
        jobs=args.jobs,
        allow_l30=not args.no_l30,
        skip_tier_a=args.skip_tier_a,
        seed=args.seed,
    )
    if args.out:
        os.makedirs(os.path.dirname(os.path.abspath(args.out)), exist_ok=True)
        with open(args.out, "w") as f:
            f.write(res["code"])
    summary = {k: v for k, v in res.items() if k != "code"}
    if args.json_out:
        with open(args.json_out, "w") as f:
            json.dump(summary, f, indent=2)
    print(json.dumps(summary, indent=2))
    sys.exit(0 if res["matched"] else 1)


if __name__ == "__main__":
    main()
