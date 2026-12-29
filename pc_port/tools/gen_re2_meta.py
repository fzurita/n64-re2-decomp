#!/usr/bin/env python3
"""gen_re2_meta.py — Build-time ROM-free metadata & symbol/layout generator for RE2 PC Port.

Reads:
  - decomp/config/segments.json
  - decomp/config/tu_map.json
  - decomp/linker/symbol_addrs.ld
  - decomp/linker/seg_*.ld
  - decomp/build/elf/*.elf & decomp/build/bin/*.bin & decomp/build/matching/**/*.o

Generates (with ZERO retail ROM code/data bytes embedded!):
  1. pc_port/src/loader/pc_embedded_meta.c   (blob table + fnptr rows)
  2. pc_port/src/data_symbols.S              (guest VA mirror absolute binds)
  3. pc_port/src/fn_aliases.ld               (Slot 0/1 enemy entry + libultra aliases)
  4. pc_port/src/loader/pc_data_layout_table.c (typed endianness span table)
"""
import collections
import hashlib
import json
import os
import pathlib
import re
import struct
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
DECOMP = ROOT / "decomp"
PCPORT = ROOT / "pc_port"

NM_BIN = str(ROOT / ".toolchain/binutils/usr/bin/mips-linux-gnu-nm")
NM_ENV = dict(os.environ)
NM_ENV["LD_LIBRARY_PATH"] = str(ROOT / ".toolchain/binutils/usr/lib/x86_64-linux-gnu")
if not os.path.exists(NM_BIN):
    NM_BIN = "nm"

# N64 RCP MMIO registers (KSEG1)
RE2_MMIO_BINDS = {
    "OS_AI_DRAM_ADDR_REG": 0xA4500000,
    "OS_AI_LEN_REG": 0xA4500004,
    "OS_PI_STATUS_REG": 0xA4600010,
    "OS_SI_DRAM_ADDR_REG": 0xA4800000,
    "OS_SI_PIF_ADDR_RD64B_REG": 0xA4800004,
    "OS_SI_PIF_ADDR_WR64B_REG": 0xA4800010,
    "OS_SP_DRAM_ADDR_REG": 0xA4040004,
    "OS_SP_MEM_ADDR_REG": 0xA4040000,
    "OS_SP_RD_LEN_REG": 0xA4040008,
    "OS_SP_STATUS_REG": 0xA4040010,
    "OS_SP_WR_LEN_REG": 0xA404000C,
    "OS_VI_CURRENT_REG": 0xA4400010,
}

# Fixed N64 RDRAM markers that stay at their native N64 VA (not relocated overlay .data)
FIXED_NATIVE_SYMS = {
    "g_title_ovl_base",
    "g_mode_ovl_base",
    "g_rdram_post_ovl_base",
}

# ovl02_data symbols referenced by ovl01 (fmv_player.c)
OVL02_SHARED_DATA_SYMS = {
    "g_fmv_ovl_fb_addrs",
    "g_fmv_ovl_fb_index",
    "g_fmv_ovl_yuv_planes",
    "g_fmv_ovl_skip_flag",
}

# Standard host libc/libm/libgcc functions never emitted in data_symbols.S
HOST_STDLIB_FUNCS = {
    "memcpy", "memmove", "memset", "memcmp",
    "bcopy", "bzero", "bcmp",
    "strchr", "strlen", "strcmp", "strncmp", "strcpy", "strncpy", "strcat",
    "sprintf", "snprintf", "vsprintf", "vsnprintf",
    "ldiv", "lldiv", "div", "abs", "labs",
    "cosf", "sinf", "sqrtf", "fabsf", "sqrt", "cos", "sin", "powf", "lrintf",
    "malloc", "calloc", "realloc", "free", "abort", "exit", "printf", "fprintf",
    "__divdi3", "__udivdi3", "__umoddi3", "__moddi3",
}

# Enemy slot0/slot1 entry symbol suffix -> native C entry function
ENEMY_ENTRY_MAP = {
    "zombie": "zombie_update",
    "cerberus": "cerberus_update",
    "crow": "crow_update",
    "licker": "licker_update",
    "alligator": "alligator_update",
    "licker_lab": "licker_lab_update",
    "spider": "spider_update",
    "spiderling": "spiderling_update",
    "g_embryo": "g_embryo_update",
    "g_adult": "g_adult_update",
    "roach": "roach_update",
    "tyrant": "tyrant_update",
    "super_tyrant": "super_tyrant_update",
    "wall_arms": "wall_arms_update",
    "ivy_vine": "ivy_vine_update",
    "ivy": "ivy_update",
    "ivy_tendril": "ivy_tendril_update",
    "birkin_g1": "birkin_g1_update",
    "birkin_g2": "birkin_g2_update",
    "birkin_g3": "birkin_g3_main",
    "birkin_g4": "birkin_g4_main",
    "birkin_g5": "birkin_g5_main",
    "g5_tentacle": "g5_tentacle_main",
    "dummy": "dummy_em_main",
    "moth": "moth_main",
    "larva": "larva_main",
    "cutscene_ent": "cutscene_ent_main",
    "event_ent": "event_ent_main",
}

# Explicit element width overrides for symbols declared as u8[] / generic byte buffers in C
# when they actually hold multi-byte words (s32[], u16[], etc.).
EXPLICIT_WIDTH_OVERRIDES = {
    "k_n64_sched_vi_mode_ids": 4,
    "k_camutil_room_bg_rom_id_ptrs": 4,
    "k_rdt_msg_rom_id_ptrs": 4,
}

# Explicit (va_start, size, width) spans for unnamed nested sub-tables & raw blobs
EXPLICIT_SPANS = {
    1: [
        (0x800bb680, 0x0800, 1),  # k_rsp_ucode_main3d data (S2DEX2 2.06)
        (0x800bc630, 0x0800, 1),  # k_rsp_ucode_overlay2d data (F3DEX2.Rej 2.06)
        (0x8011b750, 0x0a38, 2),  # per-room u16 BG ROM ID arrays (pointed to by 0x8011c188..)
        (0x8011c188, 0x0244, 4),  # L2 room BG pointer arrays + k_camutil_room_bg_rom_id_ptrs
        (0x80129a68, 0x0104, 2),  # per-room u16 RDT msg ROM ID arrays
        (0x80129b6c, 0x001c, 4),  # k_rdt_msg_rom_id_ptrs[7]
        (0x80136b50, 0x0250, 1),  # msx_hw_ucode_data (RSP mixer V1.1 ucode data only)
    ] + [
        span
        for k in range(22)
        for base in (0x80134510 + k * 0x112,)
        for span in (
            (base + 0x00, 0x5C, 2),  # hdr + dims + s16 clip_ids[40]
            (base + 0x5C, 0x50, 1),  # u8 clip_flags[40] + u8 clip_frame_rates[40]
            (base + 0xAC, 0x66, 2),  # s16 speech/bgm cue tables
        )
    ],
}


def parse_seg_ld_data_va(blob_name: str) -> int:
    ld_path = DECOMP / "linker" / f"seg_{blob_name}.ld"
    if not ld_path.exists():
        return 0
    txt = ld_path.read_text()
    m = re.search(r"\.data\s+(0x[0-9a-fA-F]+)\s*:", txt)
    return int(m.group(1), 16) if m else 0


def parse_symbol_addrs():
    syms = {}
    for ln in (DECOMP / "linker/symbol_addrs.ld").read_text().splitlines():
        m = re.match(r"\s*PROVIDE\(\s*([A-Za-z_]\w*)\s*=\s*(0x[0-9a-fA-F]+)\s*\)\s*;", ln)
        if m:
            syms[m.group(1)] = int(m.group(2), 16)
    return syms


def is_ieee_float_or_double_prefix(raw: bytes, pos: int) -> bool:
    """Reject 4-byte aligned IEEE-754 float/double patterns that look like ASCII
    (e.g. 0x40733333 = '@s33' = 3.8f, 0x3F666666 = '?fff' = 0.9f)."""
    if pos % 4 != 0 or pos + 4 > len(raw):
        return False
    b0 = raw[pos]
    if b0 in (0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0xBE, 0xBF, 0xC0, 0xC1, 0xC2):
        # Check if bytes 1..3 look like typical non-word float mantissa (repeated digits or punctuation)
        b1, b2, b3 = raw[pos + 1], raw[pos + 2], raw[pos + 3]
        if not (chr(b0).isalpha() and chr(b1).isalpha() and chr(b2).isalpha()):
            return True
    return False


def scan_c_extern_widths():
    """Scan all decomp/src/**/*.c extern declarations to infer (width, is_array)."""
    widths = {}  # sym_name -> (width, is_array)
    ext_re = re.compile(
        r"^\s*extern\s+(?:const\s+|volatile\s+)*"
        r"([A-Za-z_]\w*(?:\s*\*+)?)\s+([A-Za-z_]\w*)(\s*(?:\[[^\]]*\])*)\s*;"
    )
    f5ptr_re = re.compile(
        r"^\s*extern\s+(?:const\s+|volatile\s+)*"
        r"F5_F?PTR_CELL\s*\(.*\)\s+([A-Za-z_]\w*)(\s*(?:\[[^\]]*\])*)\s*;"
    )
    type_w = {
        "u8": 1, "s8": 1, "char": 1,
        "u16": 2, "s16": 2, "short": 2,
        "u32": 4, "s32": 4, "f32": 4, "int": 4, "float": 4, "F5Ptr32": 4,
        "u64": 8, "s64": 8, "f64": 8, "double": 8, "OSTime": 8,
    }
    for p in sorted((DECOMP / "src").rglob("*.c")):
        for ln in p.read_text(errors="replace").splitlines():
            s = ln.lstrip()
            if not s.startswith("extern "):
                continue
            mf = f5ptr_re.match(ln)
            if mf:
                nm, arr = mf.group(1), ("[" in mf.group(2))
                widths[nm] = (4, arr)
                continue
            if "(" in ln:
                continue
            m = ext_re.match(ln)
            if not m:
                continue
            ty = m.group(1).strip()
            nm = m.group(2)
            arr = "[" in m.group(3)
            if "*" in ty:
                w = 4
            elif ty in type_w:
                w = type_w[ty]
            else:
                continue
            prev = widths.get(nm)
            if prev is None or (prev[0] == 4 and w in (1, 2, 8)):
                widths[nm] = (w, arr)
            elif prev[0] == w and arr and not prev[1]:
                widths[nm] = (w, True)
    return widths


def build_blob_layout(entry_idx: int, data_va: int, raw: bytes, sym_list, ext_widths: dict):
    """Assign an explicit width (1, 2, 4, 8) to every byte of [data_va, data_va + len(raw))."""
    n = len(raw)
    if n == 0:
        return []
    # Default width = 4 (or 1 for unaligned tail)
    wmap = bytearray([4] * n)
    locked = bytearray(n)

    # 1. Explicit exact spans (raw microcode blobs, nested room u16/ptr tables, etc.)
    for va_s, sz, w in EXPLICIT_SPANS.get(entry_idx, []):
        off = va_s - data_va
        if 0 <= off < n:
            end = min(n, off + sz)
            for i in range(off, end):
                wmap[i] = w
                locked[i] = 1

    # 2. Symbol-bounded extern type widths
    sorted_syms = sorted(sym_list, key=lambda x: x[0])
    for idx, (sva, snm) in enumerate(sorted_syms):
        off = sva - data_va
        if off < 0 or off >= n:
            continue
        next_off = (sorted_syms[idx + 1][0] - data_va) if idx + 1 < len(sorted_syms) else n
        next_off = min(n, max(off, next_off))

        is_str_name = (
            snm.startswith("k_tag_")
            or snm.startswith("k_str_")
            or snm.startswith("k_fmt_")
            or any(k in snm for k in ("_str", "_fmt", "_text", "_msg", "_name", "_ucode", "_tex", "_clut", "_img", "_bmp", "_pal"))
        )
        if snm in EXPLICIT_WIDTH_OVERRIDES:
            w, is_arr = EXPLICIT_WIDTH_OVERRIDES[snm], True
        elif is_str_name and snm not in ("k_rdt_msg_rom_id_ptrs", "k_msg_choice_cursor_str"):
            w, is_arr = 1, True
        elif snm in ext_widths:
            w, is_arr = ext_widths[snm]
        elif is_str_name:
            w, is_arr = 1, True
        else:
            continue

        # Never let a scalar u8/u16/u32/u64 smear across unnamed tables after it!
        if not is_arr:
            span_end = min(next_off, off + w)
        else:
            span_end = next_off
            # If it's a single C string label (k_tag_*, k_str_*, k_fmt_*), stop after its NUL + 4B pad
            if (snm.startswith("k_tag_") or snm.startswith("k_str_") or snm.startswith("k_fmt_")) and w == 1:
                z = off
                while z < next_off and raw[z] != 0:
                    z += 1
                if z < next_off:
                    z += 1
                    while z < next_off and (z % 4) != 0 and raw[z] == 0:
                        z += 1
                    span_end = z

        span_len = span_end - off
        if w > 1 and (off % w != 0 or span_len % w != 0):
            w = 1
        for i in range(off, span_end):
            if not locked[i]:
                wmap[i] = w
                if w in (1, 2, 8):
                    locked[i] = 1

    # 3. Null-terminated ASCII string detector on unlocked 4-byte-aligned spans
    # (with RS64 IEEE-754 float-prefix rejection!)
    i = 0
    while i < n:
        if locked[i]:
            i += 1
            continue
        # Look for >= 4 printable ASCII bytes followed by NUL(s) to 4B boundary
        if 0x20 <= raw[i] <= 0x7E and not is_ieee_float_or_double_prefix(raw, i):
            j = i
            while j < n and not locked[j] and (0x20 <= raw[j] <= 0x7E or raw[j] in (0x09, 0x0A, 0x0D)):
                j += 1
            if j - i >= 4 and j < n and raw[j] == 0:
                # Include trailing NUL padding up to next 4-byte boundary
                k = j
                while k < n and not locked[k] and raw[k] == 0 and (k % 4 != 0 or k == j):
                    k += 1
                while k < n and not locked[k] and raw[k] == 0 and k % 4 != 0:
                    k += 1
                # Extra safety: require at least 2 letters or '%' (printf) to avoid binary tables
                sbytes = raw[i:j]
                alpha = sum(1 for b in sbytes if (0x41 <= b <= 0x5A) or (0x61 <= b <= 0x7A) or b == 0x25)
                if alpha >= 2:
                    for p in range(i, k):
                        wmap[p] = 1
                        locked[p] = 1
                    i = k
                    continue
        i += 1

    # 4. Enforce alignment legality for every run (e.g. w=4 requires off%4==0 and len%4==0)
    # Walk byte-by-byte and coalesce into valid (va, size, width) spans
    spans = []
    pos = 0
    while pos < n:
        w = wmap[pos]
        if w > 1 and pos % w != 0:
            # Emit only the unaligned prefix bytes up to the next w-byte boundary!
            next_aligned = min(n, (pos + w - 1) & ~(w - 1))
            end = pos + 1
            while end < next_aligned and wmap[end] == w:
                end += 1
            spans.append((data_va + pos, end - pos, 1, entry_idx))
            pos = end
            continue
        end = pos + 1
        while end < n and wmap[end] == w:
            end += 1
        # Trim end so (end - pos) is a multiple of w
        if w > 1:
            usable = ((end - pos) // w) * w
            if usable == 0:
                spans.append((data_va + pos, end - pos, 1, entry_idx))
                pos = end
                continue
            spans.append((data_va + pos, usable, w, entry_idx))
            pos += usable
            if pos < end:
                spans.append((data_va + pos, end - pos, 1, entry_idx))
                pos = end
        else:
            spans.append((data_va + pos, end - pos, 1, entry_idx))
            pos = end
    return spans


def main():
    seg_cfg = json.loads((DECOMP / "config/segments.json").read_text())
    tu_map = json.loads((DECOMP / "config/tu_map.json").read_text())["tus"]
    ld_syms = parse_symbol_addrs()
    ext_widths = scan_c_extern_widths()

    # 1. Build blob table (boot, ovl01, ovl02..ovl38)
    blobs_raw = seg_cfg["blobs"]
    ordered_names = ["boot", "ovl01"] + sorted(
        (k for k in blobs_raw if k not in ("boot", "ovl01")),
        key=lambda k: blobs_raw[k]["entry_idx"],
    )

    pc_ovl_data_cursor = 0x80800000
    blobs = []
    blob_by_name = {}
    for bname in ordered_names:
        info = blobs_raw[bname]
        entry_idx = int(info["entry_idx"])
        rom_off = int(info["rom_off"], 16)
        comp_size = int(info["comp_size"], 16)
        raw_size = int(info["raw_size"], 16)
        orig_vma = int(info["vma"], 16)
        orig_data_va = parse_seg_ld_data_va(bname)
        if orig_data_va:
            data_size = (orig_vma + raw_size) - orig_data_va
        else:
            data_size = 0

        if bname in ("boot", "ovl01", "ovl03"):
            pc_data_va = orig_data_va
        elif data_size > 0:
            pc_data_va = pc_ovl_data_cursor
            pc_ovl_data_cursor = (pc_ovl_data_cursor + data_size + 15) & ~15
        else:
            pc_data_va = 0

        bss_va = 0
        bss_size = 0
        if bname == "boot":
            bss_va = 0x800138a0
            bss_size = 0x80018a80 - bss_va
        elif bname == "ovl01":
            bss_va = 0x80136da0
            bss_size = 0x8015b030 - bss_va

        rec = {
            "name": bname,
            "entry_idx": entry_idx,
            "rom_off": rom_off,
            "comp_size": comp_size,
            "raw_size": raw_size,
            "orig_vma": orig_vma,
            "orig_data_va": orig_data_va,
            "data_size": data_size,
            "pc_data_va": pc_data_va,
            "bss_va": bss_va,
            "bss_size": bss_size,
        }
        blobs.append(rec)
        blob_by_name[bname] = rec

    # 2. Scan decomp/build/matching/**/*.o to determine exact per-blob defined & undefined symbols
    blob_objs = collections.defaultdict(list)
    for tu in tu_map:
        bname = tu["section"].strip(".").split(".")[0]
        rel = tu["src"].removeprefix("src/").removesuffix(".c") + ".o"
        obj = DECOMP / "build/matching" / rel
        if obj.exists():
            blob_objs[bname].append(str(obj))

    sym_ref_blobs = collections.defaultdict(set)
    defined_text_by_blob = collections.defaultdict(set)
    defined_data_c = set()
    for bname, objs in sorted(blob_objs.items()):
        out = subprocess.check_output([NM_BIN, "-g"] + objs, env=NM_ENV, text=True)
        for ln in out.splitlines():
            p = ln.split()
            if len(p) == 2 and p[0] == "U":
                sym_ref_blobs[p[1]].add(bname)
            elif len(p) == 3:
                if p[1] in ("T", "W"):
                    defined_text_by_blob[bname].add(p[2])
                elif p[1] in ("D", "B", "R", "G", "S", "C"):
                    defined_data_c.add(p[2])

    all_defined_text = set().union(*defined_text_by_blob.values())

    # 3. Extract guest-VA -> function name rows from decomp/build/elf/*.elf
    fn_rows = []
    fn_seen = set()
    hasher = hashlib.sha256()
    for b in blobs:
        bname = b["name"]
        elf = DECOMP / "build/elf" / f"{bname}.elf"
        if elf.exists():
            hasher.update(elf.read_bytes())
            out = subprocess.check_output([NM_BIN, "--defined-only", "-g", str(elf)], env=NM_ENV, text=True)
            text_lo = b["orig_vma"]
            text_hi = b["orig_data_va"] if b["orig_data_va"] else (b["orig_vma"] + b["raw_size"])
            for ln in out.splitlines():
                p = ln.split()
                if len(p) == 3 and p[1] in ("T", "W"):
                    va = int(p[0], 16)
                    nm = p[2]
                    if nm.startswith(".") or nm.startswith("__sn64"):
                        continue
                    if text_lo <= va < text_hi:
                        key = (b["entry_idx"], va, nm)
                        if key not in fn_seen:
                            fn_seen.add(key)
                            fn_rows.append(key)
        # Also include Slot 1 relocated entry address for enemy overlays
        if bname.startswith("ovl") and b["entry_idx"] >= 11:
            # Find entry function for this enemy overlay from ENEMY_ENTRY_MAP
            for suf, fn_nm in ENEMY_ENTRY_MAP.items():
                if fn_nm in defined_text_by_blob.get(bname, set()):
                    s0_va = ld_syms.get(f"g_em_slot0_{suf}_entry")
                    s1_va = ld_syms.get(f"g_em_slot1_{suf}_entry")
                    for v in (s0_va, s1_va):
                        if v is not None:
                            key = (1, v, fn_nm)  # reachable from ovl01 table fixups too
                            if key not in fn_seen:
                                fn_seen.add(key)
                                fn_rows.append(key)
                    break

    # Also add boot & ovl01 ASM functions (GTE, GSM, libultra ASM) from symbol_addrs.ld
    extra_asm_fns = [
        (0, "osGetCount"), (0, "__osDisableInt"), (0, "os_disable_interrupts"),
        (0, "__osRestoreInt"), (0, "os_enable_interrupts"), (0, "osInvalDCache"),
        (0, "osInvalICache"), (0, "osWritebackDCache"), (0, "osWritebackDCacheAll"),
        (0, "__osGetSR"), (0, "__osSetSR"), (0, "__osSetFpcCsr"), (0, "__osGetFpcCsr"),
        (0, "boot_set_cp0_sr_asm"), (0, "boot_init_fpu_asm"),
        (1, "gte_mul_matrix_asm"), (1, "gte_apply_matrix_lv_asm"),
        (1, "gte_mul_matrix0_asm"), (1, "gte_mul_matrix2_asm"),
        (1, "gte_transpose_matrix_asm"), (1, "gte_comp_matrix_asm"),
        (1, "gte_apply_matrix_sv_asm"), (1, "gte_apply_matrix_asm"),
        (1, "gsm_lpc_weighting_filter"), (1, "gsm_synthesis_filter_add"),
        (1, "gsm_subframe_synthesis_decode"),
    ]
    for eid, nm in extra_asm_fns:
        va = ld_syms.get(nm)
        if va is not None:
            key = (eid, va, nm)
            if key not in fn_seen:
                fn_seen.add(key)
                fn_rows.append(key)

    # Also add mode overlay entry points into entry_idx=1 so k_task_mode_ovl_table in ovl01_data patches cleanly!
    mode_entries = [
        ("ovl02", 0x80180cd0, "mpeg_play_movie"),
        ("ovl03", 0x8015b030, "title_main"),
        ("ovl04", 0x8017b410, "saveui_main"),
        ("ovl05", 0x8017b4a4, "optui_main"),
        ("ovl07", 0x8016e880, "ending_main"),
        ("ovl10", 0x8017b410, "gameover_main"),
    ]
    # Verify actual function names at those VMAs from fn_rows
    by_blob_va = {(eid, va): nm for eid, va, nm in fn_rows}
    for bname, va, fallback_nm in mode_entries:
        eid = blob_by_name[bname]["entry_idx"]
        real_nm = by_blob_va.get((eid, va), fallback_nm)
        # Note: ovl04 and ovl10 both have entry at 0x8017b410!
        # We handle k_task_mode_ovl_table explicitly in pc_loader.c using seg_id!
        print(f"  Mode overlay {bname} (seg {eid}): 0x{va:08x} -> {real_nm}")

    fn_rows.sort()
    sha = hasher.hexdigest()

    # 4. Build data_symbols.S & fn_aliases.ld
    # Symbols defined in C (non-excluded TUs) or host HLE must NOT be emitted in data_symbols.S!
    # Wait: what about libultra TUs excluded in CMake? Their functions are defined by pc_hle_*.c,
    # while their globals (__osPiDevMgr, __osRunningThread, etc.) live in boot_data / boot_bss!
    # Any symbol in defined_data_c is defined as a C global in boot/zlib or boot/libultra/jdhuff/em_birkin_g3.
    # Let's check which defined_data_c live in excluded libultra TUs vs compiled C TUs!
    EXCLUDED_LIBULTRA = {
        "cosf.c", "sinf.c", "sprintf.c", "strlen.c", "xlitob.c", "memcpy.c",
        "ldiv.c", "lldiv.c", "strchr.c", "ldtob.c", "ldunscale.c", "xprintf.c",
        "proutsprintf.c", "assert.c",
        "createmesgqueue.c", "gettime.c", "jammesg.c", "recvmesg.c", "sendmesg.c",
        "virtualtophysical.c", "pigetcmdq.c", "vimgr.c", "viswapcontext.c",
        "initialize.c", "pimgr.c", "sptask.c", "sptaskstartgo.c", "sptaskyielded.c",
        "timerintr.c", "timerservicesinit.c", "settimer.c", "stoptimer.c",
        "controller.c", "contgetreaddata.c", "contstartreaddata.c", "packreaddata.c",
        "contramread.c", "contramwrite.c", "contpfs_rest.c", "motor.c",
        "pfsallocatefile.c", "pfschecker.c", "pfsfilestate.c", "pfsfreeblocks.c",
        "pfsgetstatus.c", "pfsinitpak.c", "pfsisplug.c", "pfsreadwritefile.c",
        "pfssearchfile.c", "crc.c", "idchecksum.c", "sumcalc.c",
        "createthread.c", "destroythread.c", "getthreadpri.c", "setthreadpri.c",
        "startthread.c", "stopthread.c", "thread.c", "yieldthread.c",
        "devmgr.c", "pidma.c", "epidma.c", "pirawdma.c", "epirawdma.c",
        "pirawread.c", "epirawread.c", "epirawwrite.c", "pigetstat.c", "piacs.c",
        "cartrominit.c", "leodiskinit.c", "leointerrupt.c", "leoresume.c", "leoabnormalresume.c",
        "si.c", "siacs.c", "sirawdma.c", "sirawread.c", "sirawwrite.c",
        "sp.c", "spgetstat.c", "sprawdma.c", "spsetpc.c", "spsetstat.c",
        "dpctr.c", "dpsetstat.c", "ai.c", "aisetfreq.c", "aisetnextbuf.c",
        "vi.c", "viblack.c", "vigetcurrcontext.c", "visetevent.c", "visetmode.c",
        "visetspecial.c", "visetxscale.c", "visetyscale.c", "viswapbuf.c",
        "seteventmesg.c", "setglobalintmask.c", "resetglobalintmask.c",
    }
    # Scan only COMPILED (non-excluded) C objects for defined data symbols
    compiled_defined_data = set()
    compiled_defined_text = set()
    for tu in tu_map:
        src = tu["src"]
        if src.startswith("src/boot/libultra/") and os.path.basename(src) in EXCLUDED_LIBULTRA:
            continue
        if src.startswith("src/boot/libgcc/"):
            continue
        rel = src.removeprefix("src/").removesuffix(".c") + ".o"
        obj = DECOMP / "build/matching" / rel
        if obj.exists():
            out = subprocess.check_output([NM_BIN, "-g", "--defined-only", str(obj)], env=NM_ENV, text=True)
            for ln in out.splitlines():
                p = ln.split()
                if len(p) == 3:
                    if p[1] in ("T", "W"):
                        compiled_defined_text.add(p[2])
                    elif p[1] in ("D", "B", "R", "G", "S", "C"):
                        compiled_defined_data.add(p[2])

    # Symbols provided by pc_hle_*.c (functions)
    hle_funcs = {
        "osGetCount", "__osDisableInt", "os_disable_interrupts", "__osRestoreInt",
        "os_enable_interrupts", "osInvalDCache", "osInvalICache", "osWritebackDCache",
        "osWritebackDCacheAll", "os_inval_dcache", "os_writeback_dcache", "call_66288", "__osGetSR", "__osSetSR",
        "__osSetFpcCsr", "__osGetFpcCsr", "osMapTLBRdb", "osUnmapTLBAll", "__osProbeTLB",
        "boot_set_cp0_sr_asm", "boot_init_fpu_asm",
        "__osEnqueueAndYield", "__osEnqueueThread", "__osPopThread", "__osDispatchThread",
        "__osCleanupThread", "__osDequeueThread", "__osExceptionPreamble",
        "osInitialize", "osVirtualToPhysical", "osCreateMesgQueue", "osSendMesg",
        "osRecvMesg", "osJamMesg", "osCreateThread", "osDestroyThread", "osStartThread",
        "osStopThread", "osYieldThread", "osGetThreadPri", "osSetThreadPri",
        "osSetEventMesg", "osSetIntMask", "__osSetGlobalIntMask", "__osResetGlobalIntMask",
        "osGetTime", "osSetTimer", "osStopTimer", "__osTimerServicesInit",
        "__osTimerInterrupt", "__osSetTimerIntr", "__osInsertTimer", "__osSetCompare",
        "osCreatePiManager", "osPiGetCmdQueue", "osPiGetStatus", "osPiStartDma",
        "osPiRawStartDma", "osPiRawReadIo", "__osPiRawStartDma", "__osPiCreateAccessQueue",
        "osEPiStartDma", "osEPiRawStartDma", "osEPiRawReadIo", "osEPiRawWriteIo",
        "osCartRomInit", "__osDevMgrMain", "osDriveRomInit",
        "osCreateViManager", "__osViInit", "__osViSwapContext", "__osViGetCurrentContext",
        "osViBlack", "osViSetEvent", "osViSetMode", "osViSetSpecialFeatures",
        "osViSetXScale", "osViSetYScale", "osViSwapBuffer", "osViGetCurrentFramebuffer",
        "osViGetNextFramebuffer", "osViGetStatus",
        "osSpTaskLoad", "osSpTaskStartGo", "osSpTaskYield", "osSpTaskYielded",
        "__osSpDeviceBusy", "__osSpRawStartDma", "__osSpSetPc", "__osSpSetStatus", "__osSpGetStatus",
        "osDpGetCounters", "osDpSetStatus", "osDpGetStatus",
        "osAiGetLength", "osAiGetStatus", "osAiSetFrequency", "osAiSetNextBuffer",
        "osContInit", "osContStartReadData", "osContGetReadData", "osContStartQuery",
        "osContGetQuery", "__osPackReadData", "__osSiRawStartDma", "__osSiDeviceBusy",
        "__osSiRawReadIo", "__osSiRawWriteIo", "__osSiCreateAccessQueue", "__osSiGetAccess", "__osSiRelAccess",
        "osMotorInit", "osMotorStart", "osMotorStop", "__osMotorAccess",
        "__osContRamRead", "__osContRamWrite", "__osContAddressCrc", "__osContDataCrc",
        "osPfsInitPak", "osPfsChecker", "osPfsFindFile", "osPfsAllocateFile",
        "osPfsDeleteFile", "osPfsFileState", "osPfsFreeBlocks", "osPfsReadWriteFile",
        "osPfsIsPlug", "osPfsRepairId", "__osPfsSelectBank", "__osPfsGetStatus",
        "__osGetId", "__osCheckId", "__osCheckPackId", "__osRepairPackId",
        "__osPfsRWInode", "__osSumcalc", "__osIdCheckSum",
        "gte_mul_matrix_asm", "gte_apply_matrix_lv_asm", "gte_mul_matrix0_asm",
        "gte_mul_matrix2_asm", "func_8004249c", "gte_transpose_matrix_asm",
        "gte_comp_matrix_asm", "gte_apply_matrix_sv_asm", "gte_apply_matrix_asm",
        "gsm_lpc_weighting_filter", "gsm_synthesis_filter_add", "gsm_subframe_synthesis_decode",
        "speech_player_assign_id",
        "dcache_create_dirty_range", "auddma_callback_fn", "msx_hw_ucode",
    }

    skip_data = compiled_defined_text | compiled_defined_data | hle_funcs | HOST_STDLIB_FUNCS

    # Map boot & ovl01 .text VAs -> canonical ELF function name (so code aliases in
    # symbol_addrs.ld like c_memcpy, zcalloc, k_doortrans_task_entry become fn_aliases.ld
    # instead of non-executable guest VA binds in data_symbols.S!)
    UCODE_TEXT_LABELS = {
        "gspF5Rogue_ucode_start", "k_rsp_boot_ucode_start",
        "asys_Sample", "k_rsp_boot_ucode_end",
        "k_rsp_ucode_main3d_text", "k_rsp_ucode_overlay2d_text",
        "aspF5MusyxTextStart",
    }
    va_to_fn = {}
    for eid, va, fn_nm in fn_rows:
        if eid in (0, 1) and va not in va_to_fn:
            va_to_fn[va] = fn_nm

    data_binds = []
    fn_aliases = []
    blob_data_syms = collections.defaultdict(list)  # entry_idx -> [(orig_va, name)]

    for nm, va in sorted(ld_syms.items()):
        # Handle 56 enemy slot entry symbols -> fn_aliases.ld!
        m_em = re.match(r"^g_em_slot[01]_(\w+)_entry$", nm)
        if m_em:
            suf = m_em.group(1)
            fn_aliases.append((nm, ENEMY_ENTRY_MAP[suf], va))
            continue

        if nm in skip_data:
            continue

        # Also skip any non-compiled text symbol from an excluded libultra TU that isn't data
        if nm in all_defined_text and nm not in UCODE_TEXT_LABELS:
            continue

        # Never emit a boot/ovl01 .text code address as a data symbol!
        in_boot_text = (0x80000400 <= va < 0x80011860)
        in_ovl01_text = (0x80018a80 <= va < 0x800b6a90)
        if (in_boot_text or in_ovl01_text) and nm not in UCODE_TEXT_LABELS:
            target_fn = va_to_fn.get(va)
            if target_fn and target_fn != nm:
                fn_aliases.append((nm, target_fn, va))
            continue

        # Determine if this symbol belongs to an overlay's .data section
        bind_va = va
        owner_eid = None
        if va < 0x80018a80:
            owner_eid = 0
        elif va < 0x8015b030:
            owner_eid = 1
        elif nm in FIXED_NATIVE_SYMS:
            owner_eid = None
        elif nm in OVL02_SHARED_DATA_SYMS:
            b = blob_by_name["ovl02"]
            owner_eid = b["entry_idx"]
            bind_va = b["pc_data_va"] + (va - b["orig_data_va"])
        else:
            owners = sorted(b for b in sym_ref_blobs.get(nm, set()) if b not in ("boot", "ovl01"))
            if len(owners) == 1:
                b = blob_by_name[owners[0]]
                if b["orig_data_va"] and b["orig_data_va"] <= va < b["orig_vma"] + b["raw_size"]:
                    owner_eid = b["entry_idx"]
                    bind_va = b["pc_data_va"] + (va - b["orig_data_va"])
            elif 0x80160410 <= va < 0x80161cf0:
                owner_eid = 3  # ovl03 stays native

        if owner_eid is not None:
            b_obj = next((bb for bb in blobs if bb["entry_idx"] == owner_eid), None)
            if b_obj and b_obj["orig_data_va"] and b_obj["orig_data_va"] <= va < b_obj["orig_data_va"] + b_obj["data_size"]:
                blob_data_syms[owner_eid].append((va, nm))

        data_binds.append((nm, bind_va))

    # Add required RS/IJIM substrate compatibility aliases in data_symbols.S
    emitted = {nm for nm, _ in data_binds}
    substrate_binds = [
        ("os_run_queue", 0x80012948),
        ("os_running_thread", 0x80012950),
        ("msgq_ptr_slot", 0x80012940),
        ("__osThreadTail", 0x80012940),
        ("__osFaultedThread", 0x80012954),
        ("osMemSize", 0x80000318),
        ("osTvType", 0x80000300),
    ] + sorted(RE2_MMIO_BINDS.items())
    for nm, va in substrate_binds:
        if nm not in emitted and nm not in skip_data:
            data_binds.append((nm, va))
            emitted.add(nm)

    data_binds.sort(key=lambda x: (x[1], x[0]))

    # 5. Generate typed static data layout spans for all blobs with .data
    all_spans = []
    for b in blobs:
        if b["data_size"] == 0:
            continue
        bin_path = DECOMP / "build/bin" / f"{b['name']}.bin"
        if not bin_path.exists():
            continue
        raw_blob = bin_path.read_bytes()
        data_off = b["orig_data_va"] - b["orig_vma"]
        data_bytes = raw_blob[data_off : data_off + b["data_size"]]
        spans = build_blob_layout(b["entry_idx"], b["orig_data_va"], data_bytes,
                                  blob_data_syms.get(b["entry_idx"], []), ext_widths)
        covered = sum(s[1] for s in spans)
        assert covered == b["data_size"], f"{b['name']}: covered {covered} != {b['data_size']}"
        all_spans.extend(spans)

    # 6. Write outputs
    # 6a. pc_port/src/data_symbols.S
    with open(PCPORT / "src/data_symbols.S", "w") as f:
        f.write("/* GENERATED by pc_port/tools/gen_re2_meta.py — DO NOT EDIT.\n")
        f.write(f" * RE2 guest VA mirror absolute symbol bindings ({len(data_binds)} symbols). */\n")
        f.write("#ifndef _WIN32\n.section .note.GNU-stack,\"\",@progbits\n#endif\n\n")
        for nm, va in data_binds:
            f.write(f".globl {nm}\n.set {nm}, 0x{va:08x}\n")

    # 6b. pc_port/src/fn_aliases.ld
    with open(PCPORT / "src/fn_aliases.ld", "w") as f:
        f.write("/* GENERATED by pc_port/tools/gen_re2_meta.py — RE2 fn aliases */\n")
        for nm, target, va in sorted(fn_aliases):
            f.write(f"PROVIDE({nm} = {target}); /* 0x{va:08x} */\n")

    # 6c. pc_port/src/loader/pc_embedded_meta.c
    with open(PCPORT / "src/loader/pc_embedded_meta.c", "w") as f:
        f.write("/* GENERATED by pc_port/tools/gen_re2_meta.py — DO NOT EDIT.\n")
        f.write(" * Metadata-only (ZERO retail ROM code/data bytes embedded).\n")
        f.write(f" * blobs={len(blobs)} fns={len(fn_rows)} sha256={sha}. */\n")
        f.write('#include "pc_loader.h"\n\n')
        f.write(f'const char pc_embedded_elf_sha256[] = "{sha}";\n\n')
        f.write("const pc_re2_blob_t pc_re2_blobs[] = {\n")
        for b in blobs:
            f.write(
                f'  {{{b["entry_idx"]}, 0x{b["rom_off"]:08x}u, 0x{b["comp_size"]:08x}u, '
                f'0x{b["raw_size"]:08x}u, 0x{b["orig_vma"]:08x}u, 0x{b["orig_data_va"]:08x}u, '
                f'0x{b["data_size"]:08x}u, 0x{b["pc_data_va"]:08x}u, 0x{b["bss_va"]:08x}u, '
                f'0x{b["bss_size"]:08x}u, "{b["name"]}"}},\n'
            )
        f.write("};\n")
        f.write(f"const unsigned int pc_re2_blobs_count = {len(blobs)}u;\n\n")
        f.write("const pc_re2_fn_t pc_re2_fns[] = {\n")
        for eid, va, nm in fn_rows:
            f.write(f'  {{0x{va:08x}u, {eid}, "{nm}"}},\n')
        f.write("};\n")
        f.write(f"const unsigned int pc_re2_fns_count = {len(fn_rows)}u;\n")

    # 6d. pc_port/src/loader/pc_data_layout_table.c
    with open(PCPORT / "src/loader/pc_data_layout_table.c", "w") as f:
        f.write("/* GENERATED by pc_port/tools/gen_re2_meta.py — DO NOT EDIT.\n")
        f.write(f" * Typed endianness spans ({len(all_spans)} spans across {len(blobs)} blobs). */\n")
        f.write('#include "pc_loader.h"\n\n')
        f.write("const pc_data_span_t g_pc_data_layout[] = {\n")
        for va, sz, w, eid in all_spans:
            f.write(f"  {{0x{va:08x}u, 0x{sz:x}u, {w}u, {eid}}},\n")
        f.write("};\n")
        f.write(f"const size_t g_pc_data_layout_count = {len(all_spans)}u;\n")

    print(f"gen_re2_meta: blobs={len(blobs)}, fns={len(fn_rows)}, data_binds={len(data_binds)}, "
          f"fn_aliases={len(fn_aliases)}, layout_spans={len(all_spans)}, "
          f"pc_ovl_data_end=0x{pc_ovl_data_cursor:08x}")


if __name__ == "__main__":
    main()
