#!/usr/bin/env python3
"""promote_tus.py — Compile, verify (dw=0 + rodata=0), resolve external symbols, and promote
local `src/matching/<tu_id>.c` files into config/tu_map.json + linker/symbol_addrs.ld for RE2 N64.
"""
import argparse
import json
import os
import re
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import port_from_ijim as p

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SEG_PATH = os.path.join(DECOMP_DIR, "config", "segments.json")
EXT_SEG_DIR = os.path.join(DECOMP_DIR, "extracted", "segments")
TMP_DIR = os.path.join(DECOMP_DIR, "build", "promote_tmp")


def _pi(v):
    return int(v, 0) if isinstance(v, str) else int(v)


def load_sym_addrs(path):
    syms = {}
    if not os.path.exists(path):
        return syms
    for line in open(path):
        m = re.match(r"^\s*(?:PROVIDE\s*\(\s*)?([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+)\s*\)?\s*;", line)
        if m:
            syms[m.group(1)] = int(m.group(2), 16)
    return syms


def find_bytes_in_blob(blob, start_off, length, target, masks):
    """Exact reloc-masked search in blob[start_off : start_off + length]."""
    tlen = len(target)
    if tlen == 0 or tlen > length or (tlen & 3) != 0:
        return []
    nw = tlen // 4
    tw = struct.unpack(f">{nw}I", target)
    end = start_off + length - tlen
    # Use first non-zero masked word as quick filter
    fi = 0
    for i in range(nw):
        if masks[i] == 0xFFFFFFFF:
            fi = i
            break
    fw_val = tw[fi] & masks[fi]
    fw_mask = masks[fi]
    hits = []
    for off in range(start_off, end + 1, 4):
        w0 = struct.unpack_from(">I", blob, off + fi * 4)[0]
        if (w0 & fw_mask) != fw_val:
            continue
        bw = struct.unpack_from(f">{nw}I", blob, off)
        ok = True
        for a, b, m in zip(bw, tw, masks):
            if (a & m) != (b & m):
                ok = False
                break
        if ok:
            hits.append(off - start_off)
    return hits


def find_rodata_in_blob(blob, start_off, length, ro_bytes):
    if not ro_bytes:
        return []
    hits = []
    sub = blob[start_off : start_off + length]
    pos = 0
    while True:
        idx = sub.find(ro_bytes, pos)
        if idx < 0:
            break
        if (idx & 3) == 0:
            hits.append(idx)
        pos = idx + 1
    return hits


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("tu_ids", nargs="+", help="TU IDs relative to src/matching/ without .c")
    ap.add_argument("--profile", default="gcc281_o2_asn64")
    ap.add_argument("--section", required=True, help="e.g. .boot.text, .ovl01.text1, .ovl24.text")
    ap.add_argument("--vma", default=None, help="Optional explicit hex VMA to disambiguate duplicate hits")
    ap.add_argument("--extra-flags", default="")
    ap.add_argument("--apply", action="store_true")
    args = ap.parse_args()

    segs_cfg = json.load(open(SEG_PATH))
    segs = segs_cfg["segments"]
    sec_to_seg = {v["section"]: k for k, v in segs.items()}
    if args.section not in sec_to_seg:
        raise SystemExit(f"Unknown section {args.section}")
    seg_name = sec_to_seg[args.section]
    sc = segs[seg_name]
    bname = sc["blob"]
    blob_vma = _pi(segs_cfg["blobs"][bname]["vma"])
    seg_vma = _pi(sc["vma"])
    seg_size = _pi(sc["size"])
    blob_bytes = open(os.path.join(EXT_SEG_DIR, f"{bname}.bin"), "rb").read()
    seg_blob_off = seg_vma - blob_vma

    # Candidate data segments for rodata (same blob's data segment)
    data_segs = [k for k in segs_cfg["segment_order"] if segs[k]["blob"] == bname and segs[k]["kind"] == "data" and "rsp_" not in k]

    tu_map_path = os.path.join(DECOMP_DIR, "config", "tu_map.json")
    tu_map = json.load(open(tu_map_path))
    already = {t["id"] for t in tu_map["tus"]}

    sym_ld_path = os.path.join(DECOMP_DIR, "linker", "symbol_addrs.ld")
    existing_syms = load_sym_addrs(sym_ld_path)

    existing_ranges = {}
    for t in tu_map["tus"]:
        sec = t["section"]
        tv = int(t["text_vma"], 0)
        existing_ranges.setdefault(sec, []).append((tv, tv + t["text_size"], t["id"]))
        if t.get("rodata_vma") and t.get("rodata_size"):
            rv = int(t["rodata_vma"], 0)
            existing_ranges.setdefault("RO:" + t.get("rodata_seg", ""), []).append((rv, rv + t["rodata_size"], t["id"]))

    env = dict(os.environ)
    env["IJIM_TOOLCHAIN_DIR"] = os.path.join(os.path.dirname(DECOMP_DIR), ".toolchain")
    os.makedirs(TMP_DIR, exist_ok=True)

    promoted = []
    new_exts = {}

    for tid in args.tu_ids:
        if tid in already:
            print(f"SKIP {tid}: already in tu_map.json")
            continue
        src_c = os.path.join(DECOMP_DIR, "src", "matching", tid + ".c")
        if not os.path.exists(src_c):
            print(f"MISSING {src_c}")
            continue
        out_o = os.path.join(TMP_DIR, tid.replace("/", "_") + ".o")
        cmd = [
            sys.executable, os.path.join(DECOMP_DIR, "tools", "sn64_cc_wrap.py"),
            f"--profile={args.profile}",
            "-I", os.path.join(DECOMP_DIR, "include"),
            "-I", os.path.join(DECOMP_DIR, "include", "ultralib"),
            "-I", os.path.join(DECOMP_DIR, "include", "ultralib", "compiler", "gcc"),
            "-I", os.path.join(DECOMP_DIR, "include", "ultralib", "PR"),
            "-I", os.path.join(DECOMP_DIR, "include", "ultralib", "PRinternal"),
            "-I", os.path.join(DECOMP_DIR, "include", "ultralib", "internal"),
            "-I", DECOMP_DIR,
            f"--section={args.section}",
        ]
        if args.extra_flags:
            cmd.extend(args.extra_flags.split())
        cmd.extend([src_c, "-o", out_o])
        r = subprocess.run(cmd, env=env, capture_output=True, text=True)
        if r.returncode != 0:
            print(f"COMPILE_FAIL {tid}:\n{r.stderr[:400]}")
            continue

        shdrs, by_name, syms, rels = p.parse_elf32_obj(out_o)
        bad_sec = None
        for secn in (".data", ".bss", ".sdata", ".sbss"):
            if secn in by_name and by_name[secn]["sh_size"] > 0:
                bad_sec = f"{secn}({by_name[secn]['sh_size']}B)"
                break
        if not bad_sec:
            for s in syms:
                if s["shndx"] == 0xFFF2:
                    bad_sec = f"COMMON({s['name']})"
                    break
        if bad_sec:
            print(f"UNMAPPED_DATA {tid}: emits {bad_sec}")
            continue

        tb = by_name[args.section]["data"]
        rlist = rels.get(args.section, [])
        masks = p.build_reloc_mask(len(tb), rlist)
        hits = find_bytes_in_blob(blob_bytes, seg_blob_off, seg_size, tb, masks)
        if not hits:
            print(f"NO_MATCH {tid} ({len(tb)} B) in {seg_name}")
            continue
        target_vma = int(args.vma, 0) if args.vma is not None else None
        if target_vma is None:
            m_vma = re.search(r"_([0-9a-fA-F]{8})$", tid)
            if m_vma:
                target_vma = int(m_vma.group(1), 16)
        if len(hits) != 1:
            if target_vma is not None and (target_vma - seg_vma) in hits:
                hits = [target_vma - seg_vma]
            else:
                print(f"AMBIGUOUS {tid}: {len(hits)} hits {[hex(seg_vma+h) for h in hits[:5]]}")
                continue
        tvma = seg_vma + hits[0]

        # Check overlap with existing TUs
        overlap = None
        for s0, e0, oid in existing_ranges.get(args.section, []):
            if not (tvma + len(tb) <= s0 or tvma >= e0):
                overlap = (oid, s0, e0)
                break
        if overlap:
            print(f"OVERLAP {tid} [0x{tvma:08x}..0x{tvma+len(tb):08x}) vs {overlap[0]}")
            continue

        # Solve relocations against retail bytes
        ok_rel, solved, sec_addrs, err = p.solve_relocs(
            blob_bytes, seg_blob_off + hits[0], tvma, tb, rlist, syms, args.section
        )
        if not ok_rel:
            print(f"RELOC_ERR {tid} @ 0x{tvma:08x}: {err}")
            continue
        ro_vma_guess = sec_addrs.get(".rodata") or sec_addrs.get(".rdata")

        # Check .rodata / .rdata if present
        ro_sec = ".rodata" if ".rodata" in by_name and by_name[".rodata"]["sh_size"] > 0 else (
                 ".rdata" if ".rdata" in by_name and by_name[".rdata"]["sh_size"] > 0 else None)
        ro_seg = None
        ro_vma = None
        ro_sz = 0
        if ro_sec:
            ro_bytes = by_name[ro_sec]["data"]
            ro_sz = len(ro_bytes)
            ro_rels = rels.get(ro_sec, [])
            ro_masks = p.build_reloc_mask(ro_sz, ro_rels) if (ro_rels and (ro_sz & 3) == 0) else None

            def ro_matches_at(doff_abs):
                if ro_masks is None:
                    return blob_bytes[doff_abs : doff_abs + ro_sz] == ro_bytes
                nw = ro_sz // 4
                bw = struct.unpack_from(f">{nw}I", blob_bytes, doff_abs)
                rw = struct.unpack_from(f">{nw}I", ro_bytes, 0)
                if not all((a & m) == (b & m) for a, b, m in zip(bw, rw, ro_masks)):
                    return False
                # Verify every R_MIPS_32 reloc in rodata points to exact text_vma + addend!
                for r_off, sym_idx, r_type in ro_rels:
                    if r_type == p.R_MIPS_32:
                        sym = syms[sym_idx]
                        bw_val = struct.unpack_from(">I", blob_bytes, doff_abs + r_off)[0]
                        rw_add = struct.unpack_from(">I", ro_bytes, r_off)[0]
                        if sym["type"] == 3 and sym["name"] == args.section:
                            if bw_val != tvma + rw_add:
                                return False
                        elif sym["shndx"] > 0 and shdrs[sym["shndx"]]["name"] == args.section:
                            if bw_val != tvma + sym["value"] + rw_add:
                                return False
                return True

            # First check ro_vma_guess from relocs
            found_ro = False
            for ds in data_segs:
                dsc = segs[ds]
                dvma = _pi(dsc["vma"])
                dsz = _pi(dsc["size"])
                doff = dvma - blob_vma
                if ro_vma_guess is not None and dvma <= ro_vma_guess < dvma + dsz:
                    rel_off = ro_vma_guess - dvma
                    if ro_matches_at(doff + rel_off):
                        ro_seg = ds
                        ro_vma = ro_vma_guess
                        found_ro = True
                        break
                if ro_masks is None:
                    rhits = find_rodata_in_blob(blob_bytes, doff, dsz, ro_bytes)
                else:
                    rhits = find_bytes_in_blob(blob_bytes, doff, dsz, ro_bytes, ro_masks)
                    rhits = [h for h in rhits if ro_matches_at(doff + h)]
                if len(rhits) == 1:
                    ro_seg = ds
                    ro_vma = dvma + rhits[0]
                    found_ro = True
                    break
            if not found_ro:
                print(f"RODATA_NO_MATCH {tid} ({ro_sz} B, guess={hex(ro_vma_guess) if ro_vma_guess else None})")
                continue
            # Check rodata overlap
            ro_ov = False
            for s0, e0, oid in existing_ranges.get("RO:" + ro_seg, []):
                if not (ro_vma + ro_sz <= s0 or ro_vma >= e0):
                    print(f"RODATA_OVERLAP {tid} @ 0x{ro_vma:08x} vs {oid}")
                    ro_ov = True
                    break
            if ro_ov:
                continue

        # Verify external symbols don't conflict with existing_syms
        conflict = None
        for sname, sval in solved.items():
            if sname in existing_syms and existing_syms[sname] != sval:
                conflict = (sname, existing_syms[sname], sval)
                break
            if sname in new_exts and new_exts[sname] != sval:
                conflict = (sname, new_exts[sname], sval)
                break
        if conflict:
            print(f"SYM_CONFLICT {tid}: {conflict[0]} existing=0x{conflict[1]:08x} new=0x{conflict[2]:08x}")
            continue

        entry = {
            "id": tid,
            "profile": args.profile,
            "section": args.section,
            "text_vma": f"0x{tvma:08x}",
            "text_size": len(tb),
        }
        if args.extra_flags:
            entry["extra_flags"] = args.extra_flags
        if ro_seg and ro_vma is not None:
            entry["rodata_seg"] = ro_seg
            entry["rodata_vma"] = f"0x{ro_vma:08x}"
            entry["rodata_size"] = ro_sz
            existing_ranges.setdefault("RO:" + ro_seg, []).append((ro_vma, ro_vma + ro_sz, tid))
        existing_ranges.setdefault(args.section, []).append((tvma, tvma + len(tb), tid))
        promoted.append(entry)
        for k, v in solved.items():
            if k not in existing_syms:
                new_exts[k] = v
        ro_str = f" +rodata 0x{ro_vma:08x} ({ro_sz} B)" if ro_vma else ""
        print(f"OK {tid} @ 0x{tvma:08x} ({len(tb)} B){ro_str} [{len(solved)} reloc syms]")

    if args.apply and promoted:
        tu_map["tus"].extend(promoted)
        tu_map["tus"].sort(key=lambda t: (t["section"], int(t["text_vma"], 0)))
        with open(tu_map_path, "w") as f:
            json.dump(tu_map, f, indent=2)
        if new_exts:
            with open(sym_ld_path, "a") as f:
                for k in sorted(new_exts):
                    f.write(f"PROVIDE({k} = 0x{new_exts[k]:08x});\n")
        print(f"APPLIED: +{len(promoted)} TUs, +{len(new_exts)} new symbols")
    else:
        print(f"SUMMARY: {len(promoted)}/{len(args.tu_ids)} verified (dry-run={not args.apply})")


if __name__ == "__main__":
    main()
