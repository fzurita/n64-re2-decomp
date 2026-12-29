#!/usr/bin/env python3
"""progress_report.py — Report matched C functions & bytes across Resident Evil 2 N64."""
import json
import os

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    segs_cfg = json.load(open(os.path.join(DECOMP_DIR, "config", "segments.json")))
    fns_cfg = json.load(open(os.path.join(DECOMP_DIR, "config", "functions.json")))
    tu_cfg = json.load(open(os.path.join(DECOMP_DIR, "config", "tu_map.json")))
    hard_cfg = json.load(open(os.path.join(DECOMP_DIR, "config", "hard_functions.json")))

    tus = tu_cfg["tus"]
    matched_ranges = {}
    matched_bytes_by_sec = {}
    for t in tus:
        sec = t["section"]
        tv = int(t["text_vma"], 0)
        ts = t["text_size"]
        matched_ranges.setdefault(sec, []).append((tv, tv + ts))
        matched_bytes_by_sec[sec] = matched_bytes_by_sec.get(sec, 0) + ts

    total_fns = len(fns_cfg["functions"])
    total_bytes = fns_cfg["total_text_bytes"]
    matched_fns = 0
    matched_bytes = sum(t["text_size"] for t in tus)
    rodata_bytes = sum(t.get("rodata_size", 0) for t in tus)

    for fn in fns_cfg["functions"]:
        sec = fn["section"]
        fv = int(fn["vma"], 0)
        for s0, e0 in matched_ranges.get(sec, []):
            if s0 <= fv < e0:
                matched_fns += 1
                break

    hard_cnt = len(hard_cfg.get("functions", {}))
    pct_b = 100.0 * matched_bytes / total_bytes if total_bytes else 0.0
    pct_f = 100.0 * matched_fns / total_fns if total_fns else 0.0
    print(f"Matched TUs      : {len(tus)}")
    print(f"Matched Functions: {matched_fns:,} / {total_fns:,} ({pct_f:.2f}%)")
    print(f"Matched .text    : {matched_bytes:,} / {total_bytes:,} B ({pct_b:.2f}%) (+{rodata_bytes:,} B .rodata)")
    print(f"Hard Queue       : {hard_cnt}")

    # Per major bucket
    buckets = {"boot": [0, 0], "ovl01": [0, 0], "ovl02..38": [0, 0]}
    for sname, sc in segs_cfg["segments"].items():
        if sc["kind"] != "text":
            continue
        b = sc["blob"]
        bk = b if b in ("boot", "ovl01") else "ovl02..38"
        buckets[bk][1] += sc["size"]
        buckets[bk][0] += matched_bytes_by_sec.get(sc["section"], 0)
    for bk, (m, tot) in buckets.items():
        print(f"  {bk:10s}: {m:8,} / {tot:8,} B ({100.0*m/tot:5.2f}%)")


if __name__ == "__main__":
    main()
