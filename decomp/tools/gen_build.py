#!/usr/bin/env python3
"""gen_build.py — Generate rom_extract_manifest.json, per-blob linker scripts, and Makefile
from config/segments.json and config/tu_map.json for Resident Evil 2 N64 (NREE Rev A).
"""
import json
import os

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SEG_PATH = os.path.join(DECOMP_DIR, "config", "segments.json")
TU_PATH = os.path.join(DECOMP_DIR, "config", "tu_map.json")
MANIFEST_PATH = os.path.join(DECOMP_DIR, "config", "rom_extract_manifest.json")
LD_DIR = os.path.join(DECOMP_DIR, "linker")
MK_PATH = os.path.join(DECOMP_DIR, "Makefile")


def _parse_int(v):
    return int(v, 0) if isinstance(v, str) else int(v)


def _carve_segment(seg_name, seg_cfg, blob_vma, claims, blob_file_name):
    base_vma = _parse_int(seg_cfg["vma"])
    seg_size = _parse_int(seg_cfg["size"])
    end_vma = base_vma + seg_size
    kind = seg_cfg["kind"]
    section = seg_cfg["section"]
    prefix = f"{blob_file_name}/{seg_name}"

    claims = sorted(claims, key=lambda c: c[0])
    prev_end = base_vma
    for cs, ce, obj, _ in claims:
        if cs < base_vma or ce > end_vma or cs >= ce:
            raise SystemExit(
                f"Claim {obj} [{cs:#x}..{ce:#x}) out of bounds for {seg_name} [{base_vma:#x}..{end_vma:#x})"
            )
        if cs < prev_end:
            raise SystemExit(
                f"Overlapping claim {obj} at {cs:#x} < prev_end {prev_end:#x} in {seg_name}"
            )
        prev_end = ce

    entries = []
    residuals = []
    cur = base_vma
    idx = 0

    def add_residual(s, e):
        nonlocal idx
        if s >= e:
            return
        mod_id = f"{prefix}_{idx:03d}"
        idx += 1
        syms = []
        if seg_name == "boot_text" and s == base_vma:
            syms.append([0, "EntryPoint", "FUNC", 160])
        residuals.append({
            "id": mod_id,
            "blob": blob_file_name,
            "kind": kind,
            "section": section,
            "vma": f"0x{s:08x}",
            "blob_off": s - blob_vma,
            "size": e - s,
            "symbols": syms,
        })
        entries.append(("residual", f"build/res/{mod_id}.o", section, mod_id, kind))

    for idx_c, (cs, ce, obj, in_sec) in enumerate(claims):
        if cs > cur:
            add_residual(cur, cs)
        entries.append(("matched", obj, in_sec, None, None))
        cur = ce
        if kind == "data" and (cur & 3) != 0:
            aligned = (cur + 3) & ~3
            nxt_cs = claims[idx_c + 1][0] if (idx_c + 1) < len(claims) else end_vma
            if aligned <= nxt_cs:
                cur = aligned

    if cur < end_vma:
        add_residual(cur, end_vma)

    return entries, residuals


def write_ld_script(path, blob_vma, seg_entries_list, sym_ld_file="linker/symbol_addrs.ld", entry_sym=None):
    lines = [
        "OUTPUT_ARCH(mips)",
        "OUTPUT_FORMAT(elf32-tradbigmips)",
    ]
    if entry_sym:
        lines.append(f"ENTRY({entry_sym})")
    if sym_ld_file:
        lines.append(f"INCLUDE {sym_ld_file}")
    lines.append("SECTIONS {")
    lines.append(f"    . = 0x{blob_vma:08x};")
    for sec_name, vma, entries in seg_entries_list:
        lines.append(f"    {sec_name} 0x{vma:08x} : {{")
        for kind, obj, in_sec, _, _ in entries:
            lines.append(f"        {obj}({in_sec})")
        lines.append("    }")
    lines.append("    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.pdr) *(.note*) *(.comment) *(.eh_frame) }")
    lines.append("}")
    lines.append("")
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w") as f:
        f.write("\n".join(lines))


def main():
    segs_cfg = json.load(open(SEG_PATH))
    tu_cfg = json.load(open(TU_PATH)) if os.path.exists(TU_PATH) else {"tus": []}
    tus = tu_cfg.get("tus", [])

    segs = segs_cfg["segments"]
    sec_to_seg = {v["section"]: k for k, v in segs.items()}

    # Group claims per segment
    claims = {k: [] for k in segs}
    slot2_blobs = {r["src_blob"] for r in segs_cfg["reloc_entries"]}
    claims_slot2 = {k: [] for k in segs if segs[k]["blob"] in slot2_blobs}

    for t in tus:
        tid = t["id"]
        obj = f"build/matching/{tid}.o"
        sec = t["section"]
        seg_name = sec_to_seg[sec]
        tv = _parse_int(t["text_vma"])
        ts = _parse_int(t["text_size"])
        claims[seg_name].append((tv, tv + ts, obj, sec))
        if t.get("rodata_seg") and t.get("rodata_size", 0) > 0:
            rv = _parse_int(t["rodata_vma"])
            rs = _parse_int(t["rodata_size"])
            claims[t["rodata_seg"]].append((rv, rv + rs, obj, ".rodata* .rdata*"))

        # Slot-2 mirror for enemy overlays (ovl11..ovl38): shift VMA by +0xcb90
        bname = segs[seg_name]["blob"]
        if bname in slot2_blobs:
            delta = 0x8016e880 - 0x80161cf0
            obj2 = f"build/matching/{tid}.o"
            claims_slot2[seg_name].append((tv + delta, tv + delta + ts, obj2, sec))
            if t.get("rodata_seg") and t.get("rodata_size", 0) > 0:
                rv = _parse_int(t["rodata_vma"])
                rs = _parse_int(t["rodata_size"])
                claims_slot2[t["rodata_seg"]].append((rv + delta, rv + delta + rs, obj2, ".rodata* .rdata*"))

    all_residuals = []
    blob_link_objs = {}
    blob_ld_paths = {}

    for bname, binfo in segs_cfg["blobs"].items():
        bvma = _parse_int(binfo["vma"])
        bsegs = [k for k in segs_cfg["segment_order"] if segs[k]["blob"] == bname]
        sec_entries = []
        objs = []
        for sname in bsegs:
            scfg = segs[sname]
            entries, residuals = _carve_segment(sname, scfg, bvma, claims[sname], bname)
            all_residuals.extend(residuals)
            sec_entries.append((scfg["section"], _parse_int(scfg["vma"]), entries))
            for _, obj, _, _, _ in entries:
                if obj not in objs:
                    objs.append(obj)
        ld_path = os.path.join(LD_DIR, f"seg_{bname}.ld")
        write_ld_script(
            ld_path,
            bvma,
            sec_entries,
            entry_sym="EntryPoint" if bname == "boot" else None,
        )
        blob_link_objs[bname] = objs
        blob_ld_paths[bname] = f"linker/seg_{bname}.ld"

        # Slot-2 ELF for enemy overlays (ovl11..ovl38)
        if bname in slot2_blobs:
            delta = 0x8016e880 - 0x80161cf0
            bvma2 = bvma + delta
            sec_entries2 = []
            objs2 = []
            for sname in bsegs:
                scfg = dict(segs[sname])
                scfg["vma"] = f"0x{_parse_int(scfg['vma']) + delta:08x}"
                entries2, residuals2 = _carve_segment(
                    sname, scfg, bvma2, claims_slot2[sname], f"{bname}_slot2"
                )
                all_residuals.extend(residuals2)
                sec_entries2.append((scfg["section"], _parse_int(scfg["vma"]), entries2))
                for _, obj, _, _, _ in entries2:
                    if obj not in objs2:
                        objs2.append(obj)
            ld_path2 = os.path.join(LD_DIR, f"seg_{bname}_slot2.ld")
            write_ld_script(ld_path2, bvma2, sec_entries2, sym_ld_file="linker/symbol_addrs_slot2.ld")
            blob_link_objs[f"{bname}_slot2"] = objs2
            blob_ld_paths[f"{bname}_slot2"] = f"linker/seg_{bname}_slot2.ld"

    # Generate linker/symbol_addrs_slot2.ld from linker/symbol_addrs.ld (shifting [0x80161cf0..0x8016e880) by +0xcb90)
    import re
    sym_ld_in = os.path.join(LD_DIR, "symbol_addrs.ld")
    sym_ld_s2 = os.path.join(LD_DIR, "symbol_addrs_slot2.ld")
    delta_s2 = 0x8016e880 - 0x80161cf0
    s2_lines = ["/* Auto-generated slot-2 shifted symbols (+0xcb90 for 0x80161cf0..0x8016e880) */"]
    if os.path.exists(sym_ld_in):
        for line in open(sym_ld_in):
            m = re.match(r"^\s*(?:PROVIDE\s*\(\s*)?([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+)\s*\)?\s*;", line)
            if m:
                nm, val = m.group(1), int(m.group(2), 16)
                if 0x80161cf0 <= val < 0x8016e880:
                    val += delta_s2
                s2_lines.append(f"PROVIDE({nm} = 0x{val:08x});")
    with open(sym_ld_s2, "w") as f:
        f.write("\n".join(s2_lines) + "\n")

    with open(MANIFEST_PATH, "w") as f:
        json.dump({"modules": all_residuals}, f, indent=2)

    # Generate Makefile
    mk = []
    mk.append("# Auto-generated by tools/gen_build.py — do not edit manually.")
    mk.append("ROM ?= ../Resident Evil 2 (USA) (Rev A).z64")
    mk.append("PYTHON ?= python3")
    mk.append("TOOLCHAIN_DIR ?= $(if $(RE2_TOOLCHAIN_DIR),$(RE2_TOOLCHAIN_DIR),../.toolchain)")
    mk.append("BINUTILS_DIR := $(TOOLCHAIN_DIR)/binutils/usr/bin")
    mk.append("BINUTILS_LD := $(TOOLCHAIN_DIR)/binutils/usr/lib/x86_64-linux-gnu")
    mk.append("ifeq ($(wildcard $(BINUTILS_DIR)/mips-linux-gnu-as),)")
    mk.append("AS := mips-linux-gnu-as")
    mk.append("LD := mips-linux-gnu-ld")
    mk.append("OBJCOPY := mips-linux-gnu-objcopy")
    mk.append("else")
    mk.append("AS := LD_LIBRARY_PATH=$(BINUTILS_LD) $(BINUTILS_DIR)/mips-linux-gnu-as")
    mk.append("LD := LD_LIBRARY_PATH=$(BINUTILS_LD) $(BINUTILS_DIR)/mips-linux-gnu-ld")
    mk.append("OBJCOPY := LD_LIBRARY_PATH=$(BINUTILS_LD) $(BINUTILS_DIR)/mips-linux-gnu-objcopy")
    mk.append("endif")
    mk.append("ASFLAGS := -EB -mips3 -mabi=32 -G0 -no-pad-sections")
    mk.append("INC_FLAGS := -I include -I include/ultralib -I include/ultralib/compiler/gcc -I include/ultralib/PR -I include/ultralib/PRinternal -I include/ultralib/internal -I .")
    mk.append("ZLIB_SRC := tools/zlib104")
    mk.append("Z104 := build/z104_compress")
    mk.append("")
    all_bins = [f"build/bin/{b}.bin" for b in segs_cfg["blobs"]]
    all_bins += [f"build/bin/{r['src_blob']}_slot2.bin" for r in segs_cfg["reloc_entries"]]
    mk.append(f"ALL_BINS := {' '.join(all_bins)}")
    mk.append("")
    mk.append(".PHONY: all extract extract-code verify hygiene clean")
    mk.append("all: build/re2.z64")
    mk.append("")
    mk.append("extract:")
    mk.append('\t$(PYTHON) tools/extract_assets.py --rom "$(ROM)"')
    mk.append("")
    mk.append("extract-code:")
    mk.append("\t$(PYTHON) tools/extract_assets.py --code-only")
    mk.append("")
    mk.append("$(Z104): tools/z104_compress.c")
    mk.append("\t@mkdir -p $(dir $@)")
    mk.append("\tgcc -O2 -I $(ZLIB_SRC) $< $(ZLIB_SRC)/adler32.c $(ZLIB_SRC)/compress.c $(ZLIB_SRC)/crc32.c $(ZLIB_SRC)/deflate.c $(ZLIB_SRC)/trees.c $(ZLIB_SRC)/zutil.c -o $@")
    mk.append("")
    mk.append("build/re2.z64: $(ALL_BINS) $(Z104)")
    mk.append("\t$(PYTHON) tools/pack_rom.py --z104 $(Z104) --out $@ -j 4")
    mk.append("")
    mk.append("verify: build/re2.z64")
    mk.append('\t./verify_rom.sh build/re2.z64 "$(ROM)"')
    mk.append("")
    mk.append("hygiene:")
    mk.append("\t$(PYTHON) tools/asm_hygiene_check.py --strict src/matching")
    mk.append("")
    mk.append("clean:")
    mk.append("\trm -rf build")
    mk.append("")

    # Matched C TU rules
    for t in tus:
        tid = t["id"]
        prof = t["profile"]
        sec = t["section"]
        extra = t.get("extra_flags", "")
        if tid.startswith("boot/zlib/") and "zlib104" not in extra:
            extra = (extra + " -I $(ZLIB_SRC) -DMAX_WBITS=14").strip()
        src = f"src/matching/{tid}.c"
        obj = f"build/matching/{tid}.o"
        mk.append(f"{obj}: {src}")
        mk.append("\t@mkdir -p $(dir $@)")
        mk.append(f"\tIJIM_TOOLCHAIN_DIR=$(TOOLCHAIN_DIR) $(PYTHON) tools/sn64_cc_wrap.py --profile={prof} --section={sec} $(INC_FLAGS) {extra} $< -o $@")

    # Residual ASM rules
    mk.append("")
    mk.append("build/res/%.o: extracted/code/%.s")
    mk.append("\t@mkdir -p $(dir $@)")
    mk.append("\t$(AS) $(ASFLAGS) $< -o $@")
    mk.append("")

    # Per-blob ELF & BIN rules
    for bkey, objs in blob_link_objs.items():
        ldp = blob_ld_paths[bkey]
        obj_list = " ".join(objs)
        sym_dep = "linker/symbol_addrs_slot2.ld" if bkey.endswith("_slot2") else "linker/symbol_addrs.ld"
        mk.append(f"build/elf/{bkey}.elf: {obj_list} {ldp} {sym_dep}")
        mk.append("\t@mkdir -p $(dir $@)")
        mk.append(f"\t$(LD) -EB -T {ldp} --no-check-sections -o $@")
        mk.append(f"build/bin/{bkey}.bin: build/elf/{bkey}.elf")
        mk.append("\t@mkdir -p $(dir $@)")
        mk.append("\t$(OBJCOPY) -O binary $< $@")

    with open(MK_PATH, "w") as f:
        f.write("\n".join(mk) + "\n")

    print(f"gen_build: {len(tus)} matched TUs, {len(all_residuals)} residuals, {len(blob_link_objs)} link targets")


if __name__ == "__main__":
    main()
