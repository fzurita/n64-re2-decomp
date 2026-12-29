#!/usr/bin/env python3
"""promote_m2c_exact.py — Promote verified dw=0 m2c exact matches (or match_batch outputs)
into src/matching/<group>/ and config/tu_map.json + linker/symbol_addrs.ld.
"""
import argparse
import collections
import json
import os
import subprocess
import sys

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(DECOMP_DIR, "tools"))
import asm_hygiene_check as ahc


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("json_paths", nargs="+", help="exact_matches.json or wins.json files")
    ap.add_argument("--apply", action="store_true")
    args = ap.parse_args()

    tu_map = json.load(open(os.path.join(DECOMP_DIR, "config", "tu_map.json")))
    matched_ranges = {}
    for t in tu_map["tus"]:
        tv = int(t["text_vma"], 0)
        matched_ranges.setdefault(t["section"], []).append((tv, tv + t["text_size"]))

    grouped = collections.defaultdict(list)
    dst_by_tid = {}
    skipped_overlap = 0
    skipped_hygiene = 0

    for jp in args.json_paths:
        if not os.path.exists(jp):
            continue
        items = json.load(open(jp))
        for it in items:
            if it.get("status") not in (None, "match", "solved"):
                continue
            if it.get("dw", 0) != 0 or it.get("len_diff", 0) != 0 or not it.get("ro_ok", True):
                continue
            vma = int(it["vma"], 0)
            sz = int(it["size"])
            sec = it["section"]
            prof = it["profile"]
            name = it["name"]
            blob = it.get("seg", sec.strip(".").split(".")[0]).split("_")[0]
            if any(not (vma + sz <= s0 or vma >= e0) for s0, e0 in matched_ranges.get(sec, [])):
                skipped_overlap += 1
                continue
            src_c = it.get("standalone_c") or it.get("c_src") or ""
            if not src_c and it.get("c_path") and os.path.exists(it["c_path"]):
                src_c = open(it["c_path"]).read()
            if not src_c:
                continue
            tid = f"{blob}/auto/{name}"
            dst_p = os.path.join(DECOMP_DIR, "src", "matching", tid + ".c")
            os.makedirs(os.path.dirname(dst_p), exist_ok=True)
            with open(dst_p, "w") as f:
                f.write(src_c)
            if ahc.scan(dst_p):
                os.remove(dst_p)
                skipped_hygiene += 1
                continue
            matched_ranges.setdefault(sec, []).append((vma, vma + sz))
            grouped[(sec, prof)].append(tid)
            dst_by_tid[tid] = dst_p

    total_cands = sum(len(v) for v in grouped.values())
    print(f"Prepared {total_cands} clean exact matches (skipped_overlap={skipped_overlap}, skipped_hygiene={skipped_hygiene})", flush=True)
    ok_cnt = 0
    fail_cnt = 0
    for (sec, prof), tids in sorted(grouped.items()):
        # Batch in chunks of 40 so promote_tus.py runs super fast
        for i in range(0, len(tids), 40):
            chunk = tids[i : i + 40]
            cmd = [
                sys.executable, os.path.join(DECOMP_DIR, "tools", "promote_tus.py"),
                f"--profile={prof}", f"--section={sec}",
            ]
            if args.apply:
                cmd.append("--apply")
            cmd.extend(chunk)
            r = subprocess.run(cmd, cwd=DECOMP_DIR, capture_output=True, text=True)
            ok_set = set()
            for line in r.stdout.splitlines():
                if line.startswith("OK "):
                    ok_set.add(line.split()[1])
                elif any(line.startswith(p) for p in ("COMPILE_FAIL", "NO_MATCH", "AMBIGUOUS", "OVERLAP", "RELOC_ERR", "RODATA_", "SYM_CONFLICT", "UNMAPPED_DATA")):
                    if fail_cnt < 15:
                        print("  REJECT:", line[:150])
            for tid in chunk:
                if tid in ok_set:
                    ok_cnt += 1
                else:
                    fail_cnt += 1
                    if os.path.exists(dst_by_tid[tid]):
                        os.remove(dst_by_tid[tid])
    print(f"PROMOTE_M2C_EXACT: ok={ok_cnt}, rejected={fail_cnt} (apply={args.apply})", flush=True)


if __name__ == "__main__":
    main()
