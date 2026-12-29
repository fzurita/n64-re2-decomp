#!/usr/bin/env python3
"""consolidate_tus.py — Automated, verified greedy TU consolidator for RE2 N64.

Consolidates per-function wave/auto/hard TUs into clean, contiguous module TUs
using merge_tus.py's exact verifier (dw=0, exact .rodata, zero overlap, strict hygiene).
Preserves curated library folders (boot/libultra, boot/zlib, boot/libgcc, ovl01/musyx, ovl01/audio).

Usage:
  python3 tools/consolidate_tus.py [--dry-run] [--workers 8] [--sections .ovl24.text ...]
"""
import argparse
import json
import os
import pathlib
import shutil
import sys
from concurrent.futures import ProcessPoolExecutor, as_completed

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
DECOMP_DIR = os.path.dirname(SCRIPT_DIR)
sys.path.insert(0, SCRIPT_DIR)
import merge_tus as mt
import port_from_ijim as pfi

PRESERVE_PREFIXES = (
    "boot/libultra/",
    "boot/zlib/",
    "boot/libgcc/",
    "ovl01/libjpeg/",
    "ovl01/musyx/",
    "ovl01/audio/",
)


def is_preserved(tu_id: str) -> bool:
    return any(tu_id.startswith(p) for p in PRESERVE_PREFIXES)


def target_prefix_for_section(sec: str) -> str:
    if sec == ".boot.text":
        return "boot/app/boot_app"
    if sec == ".ovl01.text1":
        return "ovl01/game/ovl01_mod"
    if sec == ".ovl01.text2":
        return "ovl01/text2/ovl01_text2"
    seg = sec.split(".")[1]
    return f"{seg}/{seg}_mod"


def _load_existing_syms():
    sym_ld_path = os.path.join(DECOMP_DIR, "linker", "symbol_addrs.ld")
    existing = {}
    import re
    for line in open(sym_ld_path):
        m = re.match(r"^\s*(?:PROVIDE\s*\(\s*)?([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+)\s*\)?\s*;", line)
        if m:
            existing[m.group(1)] = int(m.group(2), 16)
    return existing


def _try_merge_chunk(chunk, target_id, sec, blob_bytes, blob_vma, segs_cfg, tu_map, existing_syms, all_other_defs):
    profile = chunk[0]["profile"]
    src_ids = [t["id"] for t in chunk]
    src_paths = [os.path.join(DECOMP_DIR, f"src/matching/{tid}.c") for tid in src_ids]

    exp_vma = int(chunk[0]["text_vma"], 16)
    exp_end = int(chunk[-1]["text_vma"], 16) + chunk[-1]["text_size"]
    exp_size = exp_end - exp_vma

    ro_entries = [t for t in chunk if t.get("rodata_vma")]
    if ro_entries:
        exp_ro_vma = int(ro_entries[0]["rodata_vma"], 16)
        exp_ro_end = int(ro_entries[-1]["rodata_vma"], 16) + ro_entries[-1]["rodata_size"]
        exp_ro_size = exp_ro_end - exp_ro_vma
        exp_ro_seg = ro_entries[0]["rodata_seg"]
    else:
        exp_ro_vma, exp_ro_size, exp_ro_seg = None, 0, None

    merged_code = mt.merge_c_sources(src_paths, src_ids, target_id, profile)
    tmp_dir = os.path.join(DECOMP_DIR, "build", "re2_merge")
    os.makedirs(tmp_dir, exist_ok=True)
    stage_c = os.path.join(tmp_dir, target_id.replace("/", "_") + ".c")
    pathlib.Path(stage_c).write_text(merged_code)

    absorbed = set(src_ids)
    # Build all_other_defs excluding absorbed
    other_defs = {}
    for tid, defs in all_other_defs.items():
        if tid not in absorbed:
            other_defs.update(defs)

    ok, msg, res = mt.verify_merged_tu(
        stage_c, target_id, profile, sec,
        exp_vma, exp_size, exp_ro_vma, exp_ro_size, exp_ro_seg,
        absorbed, blob_bytes, blob_vma, segs_cfg, tu_map, existing_syms, other_defs,
    )
    if ok:
        return True, merged_code, res, msg
    return False, None, None, msg


def consolidate_section(sec: str, max_chunk: int = 80):
    segs_cfg = json.load(open(os.path.join(DECOMP_DIR, "config", "segments.json")))
    segs = segs_cfg["segments"]
    sec_to_seg = {v["section"]: v for v in segs.values() if v.get("section")}
    bname = sec_to_seg[sec]["blob"]
    blob_bytes = pathlib.Path(os.path.join(mt.EXT_SEG_DIR, f"{bname}.bin")).read_bytes()
    blob_vma = int(segs_cfg["blobs"][bname]["vma"], 0)
    tu_map = json.load(open(os.path.join(DECOMP_DIR, "config", "tu_map.json")))
    existing_syms = _load_existing_syms()

    sec_tus = sorted([t for t in tu_map["tus"] if t["section"] == sec], key=lambda x: int(x["text_vma"], 0))
    # Pre-index defined symbols per TU in this section
    defs_by_tu = {}
    for t in sec_tus:
        obj = os.path.join(DECOMP_DIR, "build", "matching", t["id"] + ".o")
        d = {}
        if os.path.exists(obj):
            shdrs, _, syms, _ = pfi.parse_elf32_obj(obj)
            tv = int(t["text_vma"], 0)
            for s in syms:
                if s["bind"] == 1 and 0 < s["shndx"] < len(shdrs) and s["name"]:
                    sn = shdrs[s["shndx"]]["name"]
                    if sn == sec:
                        d[s["name"]] = tv + s["value"]
                    elif sn in (".rodata", ".rdata") and t.get("rodata_vma"):
                        d[s["name"]] = int(t["rodata_vma"], 0) + s["value"]
        defs_by_tu[t["id"]] = d

    # Split into contiguous same-profile non-preserved runs (0-gap .text)
    runs = []
    cur = []
    for t in sec_tus:
        if is_preserved(t["id"]):
            if cur:
                runs.append(cur)
                cur = []
            continue
        if not cur:
            cur = [t]
            continue
        prev = cur[-1]
        p_end = int(prev["text_vma"], 0) + prev["text_size"]
        c_vma = int(t["text_vma"], 0)
        if t["profile"] == prev["profile"] and c_vma == p_end:
            cur.append(t)
        else:
            runs.append(cur)
            cur = [t]
    if cur:
        runs.append(cur)

    prefix = target_prefix_for_section(sec)
    mod_idx = 0
    actions = []  # list of dicts: {target_id, absorbed_ids, code, entry, exts, is_rename_only}

    for run in runs:
        i = 0
        n = len(run)
        while i < n:
            rem = min(n - i, max_chunk)
            # First try full remaining slice [i : i + rem]
            if rem == 1:
                t = run[i]
                mod_idx += 1
                tid = f"{prefix}_{mod_idx:03d}" if sec == ".ovl01.text1" else f"{prefix}_{mod_idx:02d}"
                # Single TU: clean rename out of wave/auto/hard dir (no merge needed!)
                src_p = os.path.join(DECOMP_DIR, f"src/matching/{t['id']}.c")
                code = pathlib.Path(src_p).read_text()
                new_e = dict(t)
                new_e["id"] = tid
                actions.append({
                    "target_id": tid,
                    "absorbed_ids": [t["id"]],
                    "code": code,
                    "entry": new_e,
                    "exts": {},
                    "merged_n": 1,
                })
                i += 1
                continue

            mod_idx += 1
            tid = f"{prefix}_{mod_idx:03d}" if sec == ".ovl01.text1" else f"{prefix}_{mod_idx:02d}"
            ok, code, res, msg = _try_merge_chunk(
                run[i : i + rem], tid, sec, blob_bytes, blob_vma, segs_cfg, tu_map, existing_syms, defs_by_tu
            )
            if ok:
                actions.append({
                    "target_id": tid,
                    "absorbed_ids": [t["id"] for t in run[i : i + rem]],
                    "code": code,
                    "entry": res["entry"],
                    "exts": res["exts"],
                    "merged_n": rem,
                })
                i += rem
                continue

            # Binary search for largest verified prefix k in [2 .. rem-1]
            lo, hi = 1, rem - 1
            best = None
            while lo < hi:
                mid = (lo + hi + 1) // 2
                ok2, code2, res2, _ = _try_merge_chunk(
                    run[i : i + mid], tid, sec, blob_bytes, blob_vma, segs_cfg, tu_map, existing_syms, defs_by_tu
                )
                if ok2:
                    best = (mid, code2, res2)
                    lo = mid
                else:
                    hi = mid - 1
            if best is not None:
                k, code2, res2 = best
                actions.append({
                    "target_id": tid,
                    "absorbed_ids": [t["id"] for t in run[i : i + k]],
                    "code": code2,
                    "entry": res2["entry"],
                    "exts": res2["exts"],
                    "merged_n": k,
                })
                i += k
            else:
                # Could not merge even 2 TUs starting at i -> keep single TU cleanly renamed
                t = run[i]
                src_p = os.path.join(DECOMP_DIR, f"src/matching/{t['id']}.c")
                code = pathlib.Path(src_p).read_text()
                new_e = dict(t)
                new_e["id"] = tid
                actions.append({
                    "target_id": tid,
                    "absorbed_ids": [t["id"]],
                    "code": code,
                    "entry": new_e,
                    "exts": {},
                    "merged_n": 1,
                })
                i += 1

    # If an overlay collapsed into exactly 1 module, name it cleanly <seg>/<seg>
    if sec.startswith(".ovl") and not sec.startswith(".ovl01") and len(actions) == 1:
        seg = sec.split(".")[1]
        actions[0]["target_id"] = f"{seg}/{seg}"
        actions[0]["entry"]["id"] = f"{seg}/{seg}"

    orig_non_pres = sum(1 for t in sec_tus if not is_preserved(t["id"]))
    return sec, orig_non_pres, actions


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--workers", type=int, default=6)
    ap.add_argument("--max-chunk", type=int, default=80)
    ap.add_argument("--sections", nargs="*", default=None)
    args = ap.parse_args()

    tu_map_path = os.path.join(DECOMP_DIR, "config", "tu_map.json")
    tu_map = json.load(open(tu_map_path))
    all_secs = sorted(set(t["section"] for t in tu_map["tus"]))
    secs = args.sections if args.sections else all_secs

    total_before = 0
    total_after = 0
    all_actions = []

    with ProcessPoolExecutor(max_workers=args.workers) as ex:
        futs = {ex.submit(consolidate_section, sec, args.max_chunk): sec for sec in secs}
        for fut in as_completed(futs):
            sec, orig_n, actions = fut.result()
            total_before += orig_n
            total_after += len(actions)
            all_actions.extend(actions)
            print(f"  {sec:14s}: {orig_n:4d} -> {len(actions):3d} TUs", flush=True)

    print(f"\nCONSOLIDATION SUMMARY: {total_before} non-library TUs -> {total_after} clean module TUs (apply={args.apply})")

    if not args.apply:
        return

    # Apply all verified actions atomically
    absorbed_all = set()
    new_entries = []
    new_exts = {}
    for act in all_actions:
        tid = act["target_id"]
        out_c = os.path.join(DECOMP_DIR, "src", "matching", tid + ".c")
        os.makedirs(os.path.dirname(out_c), exist_ok=True)
        pathlib.Path(out_c).write_text(act["code"])
        out_abs = os.path.abspath(out_c)
        for old_id in act["absorbed_ids"]:
            absorbed_all.add(old_id)
            old_c = os.path.join(DECOMP_DIR, "src", "matching", old_id + ".c")
            if os.path.abspath(old_c) != out_abs and os.path.exists(old_c):
                os.remove(old_c)
        new_entries.append(act["entry"])
        new_exts.update(act["exts"])

    tu_map["tus"] = [t for t in tu_map["tus"] if t["id"] not in absorbed_all]
    tu_map["tus"].extend(new_entries)
    tu_map["tus"].sort(key=lambda t: (t["section"], int(t["text_vma"], 0)))
    with open(tu_map_path, "w") as f:
        json.dump(tu_map, f, indent=2)
        f.write("\n")

    # Append any new external symbols via PROVIDE(...)
    existing_syms = _load_existing_syms()
    sym_ld_path = os.path.join(DECOMP_DIR, "linker", "symbol_addrs.ld")
    add_syms = {k: v for k, v in new_exts.items() if k not in existing_syms}
    if add_syms:
        with open(sym_ld_path, "a") as sf:
            for sn, sv in sorted(add_syms.items(), key=lambda kv: (kv[1], kv[0])):
                sf.write(f"PROVIDE({sn} = 0x{sv:08x});\n")

    # Remove empty directories under src/matching/
    match_root = os.path.join(DECOMP_DIR, "src", "matching")
    for root, dirs, files in os.walk(match_root, topdown=False):
        if root == match_root:
            continue
        if not os.listdir(root):
            os.rmdir(root)
    print(f"APPLIED: tu_map.json now has {len(tu_map['tus'])} total TUs (added {len(add_syms)} PROVIDE syms).")


if __name__ == "__main__":
    main()
