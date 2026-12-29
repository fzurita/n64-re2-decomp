#!/usr/bin/env python3
"""ingest_subagent_results.py — Atomically promote verified matched TUs and record hard functions
from subagent result JSON files.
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
    ap.add_argument("result_jsons", nargs="+")
    ap.add_argument("--apply", action="store_true")
    args = ap.parse_args()

    tu_map = json.load(open(os.path.join(DECOMP_DIR, "config", "tu_map.json")))
    already_ids = {t["id"] for t in tu_map["tus"]}
    matched_ranges = {}
    for t in tu_map["tus"]:
        tv = int(t["text_vma"], 0)
        matched_ranges.setdefault(t["section"], []).append((tv, tv + t["text_size"]))

    hf_path = os.path.join(DECOMP_DIR, "config", "hard_functions.json")
    hf = json.load(open(hf_path))

    grouped = collections.defaultdict(list)
    new_hard = []

    for rp in args.result_jsons:
        if not os.path.exists(rp):
            print(f"SKIP missing {rp}")
            continue
        data = json.load(open(rp))
        for m in data.get("matched", []):
            tid = m.get("tu_id")
            if not tid and m.get("file"):
                f = m["file"]
                if f.startswith("src/matching/"):
                    f = f[len("src/matching/"):]
                if f.endswith(".c"):
                    f = f[:-2]
                tid = f
            sec = m["section"]
            prof = m["profile"]
            vma = int(m["vma"], 0)
            sz = int(m["size"])
            if tid in already_ids:
                continue
            if any(vma < e0 and vma + sz > s0 for s0, e0 in matched_ranges.get(sec, [])):
                continue
            src_p = os.path.join(DECOMP_DIR, "src", "matching", tid + ".c")
            if not os.path.exists(src_p):
                print(f"MISSING_FILE {src_p}")
                continue
            if ahc.scan(src_p):
                print(f"HYGIENE_FAIL {src_p}")
                continue
            matched_ranges.setdefault(sec, []).append((vma, vma + sz))
            grouped[(sec, prof)].append((tid, f"0x{vma:08x}"))
        for h in data.get("hard", []):
            new_hard.append(h)

    ok_cnt = 0
    fail_cnt = 0
    promoted_sec_vma = []
    for (sec, prof), items in sorted(grouped.items()):
        for tid, vma in items:
            cmd = [
                sys.executable, os.path.join(DECOMP_DIR, "tools", "promote_tus.py"),
                f"--profile={prof}", f"--section={sec}", f"--vma={vma}",
            ]
            if args.apply:
                cmd.append("--apply")
            cmd.append(tid)
            r = subprocess.run(cmd, cwd=DECOMP_DIR, capture_output=True, text=True)
            if f"OK {tid} @" in r.stdout:
                ok_cnt += 1
                promoted_sec_vma.append((sec, vma))
            else:
                fail_cnt += 1
                print(f"  REJECT {tid}: {(r.stdout + r.stderr).strip()[:160]}")

    if args.apply and (new_hard or promoted_sec_vma):
        for sec, vma in promoted_sec_vma:
            hf["functions"].pop(f"{sec}:{vma}", None)
            if sec.startswith(".ovl01") or sec == ".boot.text":
                hf["functions"].pop(vma, None)
        for h in new_hard:
            key = f"{h['section']}:{h['vma']}"
            hf["functions"][key] = h
        hf["count"] = len(hf["functions"])
        json.dump(hf, open(hf_path, "w"), indent=2)

    print(f"INGEST_RESULTS: promoted={ok_cnt}, rejected={fail_cnt}, hard_logged={len(new_hard)} (apply={args.apply})")


if __name__ == "__main__":
    main()
