#!/usr/bin/env python3
"""resynth_unassigned.py — Targeted m2c re-synthesis & free-match harvester for Wave 13–14 packs
using upgraded CFG-liveness + (void) + 3,000+ matched-C prototypes in re2_symdb.py.
Strictly isolated under build/resynth_w13_14/ so running Wave 9-12 subagents are untouched.
"""
import concurrent.futures
import contextlib
import glob
import io
import json
import os
import shutil
import signal
import sys
import time

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(DECOMP_DIR, "tools"))
sys.path.insert(0, os.path.expanduser("~/opt/m2c"))

import re2_symdb
import re2_m2c_batch as mb

OUT_ROOT = os.path.join(DECOMP_DIR, "build", "resynth_w13_14")


def collect_wave_targets():
    """Return dict: group -> list of (pack_path, idx, item) from wave13_packs & wave14_packs."""
    by_group = {}
    for pat in [
        os.path.join(DECOMP_DIR, "build", "wave13_packs", "ovl01_w13_pack*.json"),
        os.path.join(DECOMP_DIR, "build", "wave14_packs", "ovls_w14_pack*.json"),
    ]:
        for pp in sorted(glob.glob(pat)):
            arr = json.load(open(pp))
            for idx, item in enumerate(arr):
                seg = item["seg"]
                grp = "ovl01" if seg.startswith("ovl01") else seg.replace("_text", "")
                by_group.setdefault(grp, []).append((pp, idx, item))
    return by_group


def build_group_contexts(grp: str, target_vmas: set, grp_dir: str):
    """Build upgraded globals_ctx.c & globals_ctx_typed.c (with abi_sigs in BOTH!) and collect manifest items."""
    os.makedirs(grp_dir, exist_ok=True)
    src_m2c_dir = os.path.join(DECOMP_DIR, "build", f"m2c_{grp}")
    old_manifest = json.load(open(os.path.join(src_m2c_dir, "m2c_manifest.json")))
    gstructs = json.load(open(os.path.join(src_m2c_dir, "global_structs_ctx.json")))

    rom, _ = re2_symdb.load_group_vmem(grp)
    db = re2_symdb.RE2SymDB(group=grp)
    code_ranges = mb._group_code_ranges(grp)
    rom_inferred_types = {}
    for cs, ce, r0 in code_ranges:
        rom_inferred_types.update(re2_symdb.infer_global_types_from_rom(rom, r0, ce - cs))
    for dvma in rom_inferred_types:
        if re2_symdb.MAIN_VMA_START <= dvma < re2_symdb.MAIN_BSS_END:
            if not any(v0 <= dvma < v1 for v0, v1, _ in code_ranges):
                db.ensure_data_symbol(dvma)

    abi_sigs = re2_symdb.infer_all_abi_signatures(rom, db)

    # Build contexts: BOTH globals_ctx.c and globals_ctx_typed.c now include upgraded abi_sigs!
    ctx_lines = list(mb.COMMON_TYPEDEFS[:10])
    for dvma, dnm in sorted(db.data_names.items()):
        ct = db.global_types.get(dvma) or rom_inferred_types.get(dvma) or "s32"
        if ct not in ("u8", "s8", "u16", "s16", "u32", "s32", "f32", "f64"):
            ct = "s32"
        ctx_lines.append(f"extern {ct} {dnm};")
    for fvma, sig in sorted(abi_sigs.items()):
        ctx_lines.append(sig["decl"])

    typed_ctx_lines = list(mb.COMMON_TYPEDEFS[:10])
    for gnm, gs in sorted(gstructs.items()):
        typed_ctx_lines.append(gs["typedef"])
    for dvma, dnm in sorted(db.data_names.items()):
        if dnm in gstructs:
            typed_ctx_lines.append(f"extern {gstructs[dnm]['sname']} *{dnm};")
        else:
            ct = db.global_types.get(dvma) or rom_inferred_types.get(dvma) or "s32"
            if ct not in ("u8", "s8", "u16", "s16", "u32", "s32", "f32", "f64"):
                ct = "s32"
            typed_ctx_lines.append(f"extern {ct} {dnm};")
    for fvma, sig in sorted(abi_sigs.items()):
        typed_ctx_lines.append(sig["decl"])

    ctx_p = os.path.join(grp_dir, "globals_ctx.c")
    tctx_p = os.path.join(grp_dir, "globals_ctx_typed.c")
    open(ctx_p, "w").write("\n".join(ctx_lines) + "\n")
    open(tctx_p, "w").write("\n".join(typed_ctx_lines) + "\n")
    json.dump(abi_sigs, open(os.path.join(grp_dir, "abi_sigs.json"), "w"))
    json.dump(gstructs, open(os.path.join(grp_dir, "global_structs_ctx.json"), "w"))

    sub_manifest = []
    for m in old_manifest:
        mvma = int(m["vma"], 16) if isinstance(m["vma"], str) else m["vma"]
        if mvma in target_vmas:
            m2 = dict(m)
            sig = abi_sigs.get(mvma, {})
            m2["is_void_proven"] = bool(sig.get("ret_proven") and sig.get("ret") == "void")
            sub_manifest.append(m2)
    return sub_manifest, ctx_p, tctx_p


def run_group(grp: str, items_info: list, workers: int = 4):
    t0 = time.time()
    grp_dir = os.path.join(OUT_ROOT, f"m2c_{grp}")
    target_vmas = {int(it["vma"], 16) if isinstance(it["vma"], str) else it["vma"] for _, _, it in items_info}
    sub_manifest, ctx_p, tctx_p = build_group_contexts(grp, target_vmas, grp_dir)
    if not sub_manifest:
        return [], {}

    # Warm m2c context caches once before spawning workers
    from m2c.main import parse_flags, run
    for cp in (ctx_p, tctx_p):
        if os.path.exists(cp + ".m2c"):
            os.remove(cp + ".m2c")
        with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
            run(parse_flags(["--target", "mips-gcc-c", "--valid-syntax", "--no-unk-inference", "--globals", "none", "--context", cp, sub_manifest[0]["s_path"]]))

    # 1. Run m2c in parallel
    synth = {}
    with concurrent.futures.ProcessPoolExecutor(
        max_workers=workers,
        initializer=mb._init_m2c_worker,
        initargs=(ctx_p, tctx_p),
    ) as ex:
        for res in ex.map(mb._decompile_one, sub_manifest, chunksize=4):
            synth[res["vma"]] = res

    # 2. Compile & score candidates using re2_m2c_batch's harvest worker
    exact = []
    scored = {}
    entries = list(synth.values())
    with concurrent.futures.ProcessPoolExecutor(
        max_workers=workers,
        initializer=mb._init_harvest_worker,
        initargs=(grp_dir, grp),
    ) as ex:
        for r in ex.map(mb._harvest_one, entries, chunksize=4):
            if not r:
                continue
            vma_int = int(r["vma"], 16) if isinstance(r["vma"], str) else r["vma"]
            scored[(r["section"], vma_int)] = r
            if r.get("status") == "exact":
                exact.append(r)

    dt = time.time() - t0
    print(f"[resynth:{grp:5s}] {len(sub_manifest):3d} fns -> exact={len(exact):2d}, scored={len(scored):3d} ({dt:.1f}s)", flush=True)
    return exact, scored


def main():
    os.makedirs(OUT_ROOT, exist_ok=True)
    workers = int(sys.argv[1]) if len(sys.argv) > 1 else 4
    by_group = collect_wave_targets()
    total_targets = sum(len(v) for v in by_group.values())
    print(f"Resynthesizing {total_targets} unassigned Wave 13-14 functions across {len(by_group)} groups (workers={workers})...", flush=True)

    all_exact = []
    all_scored = {}
    # Run ovl01 first, then overlays
    groups = sorted(by_group.keys(), key=lambda g: (0 if g == "ovl01" else 1, g))
    t_start = time.time()
    for grp in groups:
        ex, sc = run_group(grp, by_group[grp], workers=workers)
        all_exact.extend(ex)
        all_scored.update(sc)

    # Compare against existing pack entries and update packs in place where improved!
    improved_cnt = 0
    newly_compiled_cnt = 0
    exact_cnt = len(all_exact)
    total_dw_saved = 0
    for pat in [
        os.path.join(DECOMP_DIR, "build", "wave13_packs", "ovl01_w13_pack*.json"),
        os.path.join(DECOMP_DIR, "build", "wave14_packs", "ovls_w14_pack*.json"),
    ]:
        for pp in sorted(glob.glob(pat)):
            arr = json.load(open(pp))
            changed = False
            for idx, item in enumerate(arr):
                vma_int = int(item["vma"], 16) if isinstance(item["vma"], str) else item["vma"]
                r = all_scored.get((item["section"], vma_int))
                if not r or not r.get("standalone_c"):
                    continue
                old_dw = item.get("dw", 9999)
                new_dw = r.get("dw", 9999)
                if new_dw < old_dw:
                    if old_dw >= 9999:
                        newly_compiled_cnt += 1
                    else:
                        total_dw_saved += (old_dw - new_dw)
                    improved_cnt += 1
                    arr[idx] = r
                    changed = True
            if changed:
                json.dump(arr, open(pp, "w"), indent=2)

    exact_path = os.path.join(OUT_ROOT, "exact_matches.json")
    json.dump(all_exact, open(exact_path, "w"), indent=2)
    print(f"\n=== RESYNTH COMPLETE ({time.time()-t_start:.1f}s) ===", flush=True)
    print(f"  Instant exact (dw=0) matches : {exact_cnt} ({sum(x['size'] for x in all_exact)} B)", flush=True)
    print(f"  Strictly improved packs      : {improved_cnt} fns ({newly_compiled_cnt} newly compiling, -{total_dw_saved} dw on existing near-misses)", flush=True)
    print(f"  Exact matches JSON           : {exact_path}", flush=True)
    for x in all_exact[:25]:
        print(f"    EXACT: {x['seg']:12s} {x['name']:20s} {x['vma']} ({x['size']} B, tag={x['tag']}, prof={x['profile']})", flush=True)


if __name__ == "__main__":
    main()
