#!/usr/bin/env python3
"""run_all_m2c.py — Run re2_m2c_batch.py (--prep, --decompile, --harvest) across RE2 blobs."""
import argparse
import json
import os
import subprocess
import sys
import time

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
VENV_PY = os.path.join(os.path.dirname(DECOMP_DIR), ".venv", "bin", "python3")
M2C_PY = os.environ.get("M2C_PYTHON", sys.executable)
BATCH = os.path.join(DECOMP_DIR, "tools", "re2_m2c_batch.py")


def run_blob(group, workers):
    out_dir = os.path.join(DECOMP_DIR, "build", f"m2c_{group}")
    t0 = time.time()
    env = dict(os.environ, IJIM_TOOLCHAIN_DIR=os.path.join(os.path.dirname(DECOMP_DIR), ".toolchain"))
    for stage, py, extra in [
        ("--prep", VENV_PY, []),
        ("--decompile", M2C_PY, ["-j", str(workers)]),
        ("--harvest", VENV_PY, ["-j", str(workers)]),
    ]:
        cmd = [py, BATCH, "--out-dir", out_dir, "--group", group, stage] + extra
        r = subprocess.run(cmd, env=env, cwd=DECOMP_DIR)
        if r.returncode != 0:
            print(f"[ERROR] {group} {stage} failed (rc={r.returncode})", flush=True)
            return None
    ex_p = os.path.join(out_dir, "exact_matches.json")
    nm_p = os.path.join(out_dir, "near_misses.json")
    ex = json.load(open(ex_p)) if os.path.exists(ex_p) else []
    nm = json.load(open(nm_p)) if os.path.exists(nm_p) else []
    dt = time.time() - t0
    eb = sum(x["size"] for x in ex)
    n5 = sum(1 for x in nm if x["dw"] <= 5)
    n12 = sum(1 for x in nm if x["dw"] <= 12)
    print(f"[DONE] {group:6s} ({dt:5.1f}s): EXACT={len(ex):4d} ({eb:7,d} B) | dw<=5:{n5:4d} | dw<=12:{n12:4d} | near={len(nm):4d}", flush=True)
    return (group, len(ex), eb, n5, n12, len(nm))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("groups", nargs="+", help="Blob names or 'overlays' / 'all'")
    ap.add_argument("-j", "--workers", type=int, default=4)
    ap.add_argument("--skip-done", action="store_true")
    args = ap.parse_args()

    segs_cfg = json.load(open(os.path.join(DECOMP_DIR, "config", "segments.json")))
    all_blobs = list(segs_cfg["blobs"].keys())
    targets = []
    for g in args.groups:
        if g == "all":
            targets.extend(all_blobs)
        elif g == "overlays":
            targets.extend([b for b in all_blobs if b not in ("boot", "ovl01")])
        else:
            targets.append(g)

    totals = [0, 0, 0, 0, 0]
    for g in targets:
        if args.skip_done and os.path.exists(os.path.join(DECOMP_DIR, "build", f"m2c_{g}", "exact_matches.json")):
            print(f"[SKIP] {g} already harvested", flush=True)
            continue
        res = run_blob(g, args.workers)
        if res:
            for i in range(5):
                totals[i] += res[i + 1]
    print(f"\n=== ALL DONE: EXACT={totals[0]} ({totals[1]:,} B) | dw<=5:{totals[2]} | dw<=12:{totals[3]} | near={totals[4]} ===", flush=True)


if __name__ == "__main__":
    main()
