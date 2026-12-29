#!/usr/bin/env python3
"""ir_context_m2c.py — Tier A0: Zero-Peeking Binary Struct + ABI Context -> Native m2c Re-Decompilation.

Instead of only regex-patching m2c's already-emitted C text, this module infers:
  1. Whole-program global pointer-to-struct layouts (e.g. `extern _GPtr_D_80186c94 *D_80186c94;`)
     and global struct layouts directly from raw MIPS instructions (zero-peeking!).
  2. Per-function 1-level AND 2-level nested argument struct layouts (`arg0->f234[i].f60`!)
     by tracking `$a0..$a3` -> callee-saved copies -> loaded sub-pointers (`lw r2, off1(r1)` -> `off2(r2)`).
  3. Exact zero-peeking interprocedural callee prototypes (`void`/`s32`/`f32` + exact param count).

It then invokes `m2c` natively (`--target mips-gcc-c --valid-syntax --stack-structs --context <ctx.c>`)
on the function's disassembled `.s` file so `m2c`'s own IR type propagator emits typed struct accesses,
nested pointer derefs, stack structs, and clean callee calls natively.
"""
import json
import os
import pathlib
import re
import subprocess
import sys
import tempfile
from collections import Counter, defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)

import binary_oracle as bo
import global_struct_db as gsd
import re2_symdb as symdb

M2C_PYTHON = os.environ.get("M2C_PYTHON", sys.executable)
M2C_PY = os.environ.get("M2C_PY", "m2c.py")

_OP_MEM_TYPE = {
    0x20: ("s8", 1),   # lb
    0x24: ("u8", 1),   # lbu
    0x28: ("u8", 1),   # sb (unsigned default; overridden if lb/lbu seen)
    0x21: ("s16", 2),  # lh
    0x25: ("u16", 2),  # lhu
    0x29: ("s16", 2),  # sh
    0x23: ("s32", 4),  # lw
    0x2B: ("s32", 4),  # sw
    0x31: ("f32", 4),  # lwc1
    0x39: ("f32", 4),  # swc1
    0x35: ("f64", 8),  # ldc1
    0x3D: ("f64", 8),  # sdc1
}

_LOAD_OPS = {0x20, 0x21, 0x23, 0x24, 0x25, 0x31, 0x35}
_STORE_OPS = {0x28, 0x29, 0x2B, 0x39, 0x3D}
_TYPE_SIZE = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4, "f32": 4, "f64": 8, "void *": 4}
_TYPE_ALIGN = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4, "f32": 4, "f64": 8, "void *": 4}


def _pick_field_type(votes: Counter) -> str:
    """Resolve conflicting load/store votes at a single offset (loads beat generic stores)."""
    if not votes:
        return "s32"
    # Prefer pointer type if explicitly tagged
    for k in votes:
        if k.startswith("PTR:"):
            return k
    # Explicit signed/unsigned loads override generic sb/sh/sw votes
    for pref in ("f64", "f32", "s32", "u32", "s16", "u16", "s8", "u8"):
        if votes.get(f"L:{pref}", 0) > 0:
            # If both s16 & u16 loads exist, pick majority
            opp = {"s16": "u16", "u16": "s16", "s8": "u8", "u8": "s8", "s32": "u32", "u32": "s32"}.get(pref)
            if opp and votes.get(f"L:{opp}", 0) > votes.get(f"L:{pref}", 0):
                return opp
            return pref
    # Fallback to store types
    for pref in ("f64", "f32", "s32", "s16", "u16", "u8", "s8"):
        if votes.get(f"S:{pref}", 0) > 0:
            return pref
    return "s32"


def _build_struct_typedef(struct_name: str, off_votes: dict, min_fields: int = 2, max_off: int = 0x24000, sub_ptr_map: dict = None) -> tuple:
    """Build a valid C `typedef struct` from {offset: Counter(votes)}. Returns (typedef_str, total_size) or (None, 0)."""
    sub_ptr_map = sub_ptr_map or {}
    valid = {}
    for off, ctr in off_votes.items():
        if 0 <= off <= max_off:
            if off in sub_ptr_map:
                valid[off] = (f"{sub_ptr_map[off]} *", 4)
            else:
                ty = _pick_field_type(ctr)
                if ty.startswith("PTR:"):
                    valid[off] = ("void *", 4)
                else:
                    valid[off] = (ty, _TYPE_SIZE.get(ty, 4))
    if len(valid) < min_fields:
        return None, 0

    fields = []
    cursor = 0
    for off in sorted(valid):
        ty, sz = valid[off]
        al = _TYPE_ALIGN.get(ty, 4) if not ty.endswith("*") else 4
        if off < cursor:
            # Skip overlapping sub-field cleanly
            continue
        if off % al != 0:
            # Misaligned field would trigger struct padding drift — skip
            continue
        if off > cursor:
            fields.append(f"    u8 _p_{cursor:x}[{off - cursor}];")
            cursor = off
        fields.append(f"    {ty} f_{off:x};")
        cursor = off + sz

    if not fields:
        return None, 0
    return f"typedef struct {struct_name} {{\n" + "\n".join(fields) + f"\n}} {struct_name};", cursor


def infer_fn_arg_structs(words: list, fn_name: str, known_gaddrs: list = None) -> dict:
    """Zero-peeking 1-level AND 2-level nested struct inference for a function's pointer arguments
    AND global pointers/structs loaded inside the function.

    `known_gaddrs`: optional sorted list of global data VMAs already referenced in the function's
    disassembled `.s` file (zero-peeking!), so large-offset global struct accesses like
    `lui+addiu D_800c76b0 + 0x18000` fold into `D_800c76b0` at offset `0x18000 + simm` instead of
    splitting into a bogus unanchored symbol.

    Returns:
      - `arg_structs`: {arg_idx: (struct_name, typedef_str)}
      - `sub_structs`: [(sub_name, typedef_str)]
      - `gptr_structs`: {vma: (struct_name, typedef_str)}
      - `gaddr_structs`: {vma: (struct_name, typedef_str)}
    """
    known_gaddrs = sorted(set(known_gaddrs or []))

    def _anchor_gaddr(addr: int) -> tuple:
        """Anchor `addr` to the nearest preceding known global symbol within 0x30000 bytes."""
        best = None
        for ga in known_gaddrs:
            if ga <= addr and (addr - ga) <= 0x30000:
                best = ga
            elif ga > addr:
                break
        if best is not None:
            return ("gaddr", best, addr - best)
        return ("gaddr", addr, 0)

    # Abstract register provenance: reg -> ("arg", idx) | ("sub", arg_idx, off1) | ("gptr", g_vma) | ("hi", imm) | ("gaddr", g_vma, base_delta)
    env = {4: ("arg", 0), 5: ("arg", 1), 6: ("arg", 2), 7: ("arg", 3)}
    arg_votes = defaultdict(lambda: defaultdict(Counter))          # arg_idx -> off -> Counter
    sub_votes = defaultdict(lambda: defaultdict(Counter))          # (arg_idx, off1) -> off2 -> Counter
    gptr_votes = defaultdict(lambda: defaultdict(Counter))         # g_vma -> off -> Counter
    gaddr_votes = defaultdict(lambda: defaultdict(Counter))        # g_vma -> off -> Counter
    # Track callee-saved aliases so they survive across calls/branches!
    saved_env = {}

    for i, w in enumerate(words):
        d = bo.decode_mips_word(w)
        op, rs, rt, rd, fn = d["op"], d["rs"], d["rt"], d["rd"], d["fn"]
        simm = d["simm"]

        # Register moves: `addu rd, rs, $zero` or `or rd, rs, $zero` or `addiu rt, rs, 0`
        if op == 0 and fn in (0x21, 0x25) and rt == 0 and rd != 0:
            if rs in env:
                env[rd] = env[rs]
                if 16 <= rd <= 23:
                    saved_env[rd] = env[rs]
            else:
                env.pop(rd, None)
            continue
        if op == 0 and fn in (0x21, 0x25) and rs == 0 and rd != 0:
            if rt in env:
                env[rd] = env[rt]
                if 16 <= rd <= 23:
                    saved_env[rd] = env[rt]
            else:
                env.pop(rd, None)
            continue
        if op == 0x09 and simm == 0 and rt != 0:
            if rs in env:
                env[rt] = env[rs]
                if 16 <= rt <= 23:
                    saved_env[rt] = env[rs]
            else:
                env.pop(rt, None)
            continue

        # lui rt, imm
        if op == 0x0F and rt != 0:
            env[rt] = ("hi", d["imm"])
            continue

        # ori rt, rs, imm: track large offsets like `lui 1; ori 0x8000` (= 0x18000 for D_800c76b0!)
        if op == 0x0D and rt != 0:
            if rs in env and env[rs][0] == "hi":
                val = ((env[rs][1] << 16) | d["imm"]) & 0xFFFFFFFF
                if 0 < val <= 0x30000:
                    env[rt] = ("const", val)
                    if 16 <= rt <= 23:
                        saved_env[rt] = env[rt]
                    continue
            env.pop(rt, None)
            continue

        # addiu rt, rs, simm on `hi` -> anchored global address (`&D_XXXXXXXX + delta`) OR large constant
        if op == 0x09 and rs in env and env[rs][0] == "hi" and rt != 0:
            addr = ((env[rs][1] << 16) + simm) & 0xFFFFFFFF
            if (((addr + 0x8000) >> 16) & 0xFFFF) == env[rs][1] and 0x80000000 <= addr < 0x80800000:
                env[rt] = _anchor_gaddr(addr)
                if 16 <= rt <= 23:
                    saved_env[rt] = env[rt]
                continue
            if 0 < addr <= 0x30000:
                env[rt] = ("const", addr)
                if 16 <= rt <= 23:
                    saved_env[rt] = env[rt]
                continue

        # addiu rt, gaddr, simm -> carry accumulated offset on global struct!
        if op == 0x09 and rs in env and env[rs][0] == "gaddr" and rt != 0:
            _, gv, delta = env[rs]
            nd = delta + simm
            if 0 <= nd <= 0x30000:
                env[rt] = ("gaddr", gv, nd)
                if 16 <= rt <= 23:
                    saved_env[rt] = env[rt]
                continue

        # Memory loads & stores
        if op in _OP_MEM_TYPE:
            ty, sz = _OP_MEM_TYPE[op]
            is_load = op in _LOAD_OPS
            tag = ("L:" if is_load else "S:") + ty
            src_prov = env.get(rs)
            if src_prov is not None:
                kind = src_prov[0]
                if kind == "hi":
                    addr = ((src_prov[1] << 16) + simm) & 0xFFFFFFFF
                    if (((addr + 0x8000) >> 16) & 0xFFFF) == src_prov[1] and 0x80000000 <= addr < 0x80800000:
                        anch = _anchor_gaddr(addr)
                        if anch[2] > 0:
                            # Direct offset load/store into a known large global struct (`D_800c76b0 + 0x19AA8`)!
                            gaddr_votes[anch[1]][anch[2]][tag] += 1
                        elif is_load and op == 0x23:
                            # `lw rt, lo(hi)` -> loading a global scalar/pointer!
                            env[rt] = ("gptr", addr)
                            if 16 <= rt <= 23:
                                saved_env[rt] = env[rt]
                            continue
                elif kind == "arg" and 0 <= simm <= 0x4000:
                    aidx = src_prov[1]
                    arg_votes[aidx][simm][tag] += 1
                    if is_load and op == 0x23 and rt != 0:
                        # Might be a nested pointer `arg->f_off`! Track it in `env[rt]`.
                        env[rt] = ("sub", aidx, simm)
                        if 16 <= rt <= 23:
                            saved_env[rt] = env[rt]
                        continue
                elif kind == "sub" and 0 <= simm <= 0x4000:
                    _, aidx, off1 = src_prov
                    sub_votes[(aidx, off1)][simm][tag] += 1
                    arg_votes[aidx][off1][f"PTR:{off1}"] += 1
                elif kind == "gptr" and 0 <= simm <= 0x4000:
                    gptr_votes[src_prov[1]][simm][tag] += 1
                elif kind == "gaddr":
                    tot_off = src_prov[2] + simm
                    if 0 <= tot_off <= 0x30000:
                        gaddr_votes[src_prov[1]][tot_off][tag] += 1

            if is_load and rt != 0 and op < 0x30:
                env.pop(rt, None)
            continue

        # Call clobbers caller-saved registers (preserve saved_env $s0-$s7!)
        if op == 0x03 or (op == 0 and fn == 0x09):
            for r in list(env):
                if r not in saved_env:
                    env.pop(r, None)
            for r, p in saved_env.items():
                env[r] = p
            continue

        # Branch/jump: keep saved_env + arg0..3 if not overwritten
        if op == 0 and rd != 0 and fn not in (0x08, 0x18, 0x19, 0x1A, 0x1B):
            # Fold `addu rd, gaddr, const` (GCC 2.8.1's `lui+ori 0x18000; addu` for large structs like D_800c76b0!)
            if fn == 0x21 and rs in env and env[rs][0] == "gaddr" and rt in env and env[rt][0] == "const":
                nd = env[rs][2] + env[rt][1]
                if 0 <= nd <= 0x30000:
                    env[rd] = ("gaddr", env[rs][1], nd)
                    if 16 <= rd <= 23: saved_env[rd] = env[rd]
                    continue
            if fn == 0x21 and rt in env and env[rt][0] == "gaddr" and rs in env and env[rs][0] == "const":
                nd = env[rt][2] + env[rs][1]
                if 0 <= nd <= 0x30000:
                    env[rd] = ("gaddr", env[rt][1], nd)
                    if 16 <= rd <= 23: saved_env[rd] = env[rd]
                    continue
            # Keep provenance on `addu rd, sub_ptr, idx_offset` (array indexing into sub-pointer!)
            if fn == 0x21 and (rs in env and env[rs][0] in ("sub", "gaddr", "gptr")):
                env[rd] = env[rs]
            elif fn == 0x21 and (rt in env and env[rt][0] in ("sub", "gaddr", "gptr")):
                env[rd] = env[rt]
            else:
                env.pop(rd, None)
        elif op in (8, 9, 10, 11, 12, 13, 14) and rt != 0:
            env.pop(rt, None)

    sub_structs = []
    sub_ptr_by_arg = defaultdict(dict)
    for (aidx, off1), votes in sorted(sub_votes.items()):
        sname = f"_Sub_{aidx}_{off1:x}"
        td, _ = _build_struct_typedef(sname, votes, min_fields=1, max_off=0x4000)
        if td:
            sub_structs.append((sname, td))
            sub_ptr_by_arg[aidx][off1] = sname

    arg_structs = {}
    for aidx, votes in sorted(arg_votes.items()):
        sname = f"_Arg_{aidx}"
        td, _ = _build_struct_typedef(sname, votes, min_fields=2, max_off=0x4000, sub_ptr_map=sub_ptr_by_arg.get(aidx))
        if td:
            arg_structs[aidx] = (sname, td)

    gptr_structs = {}
    for gvma, votes in sorted(gptr_votes.items()):
        sname = f"_GPtr_{gvma:08x}"
        td, _ = _build_struct_typedef(sname, votes, min_fields=2, max_off=0x4000)
        if td:
            gptr_structs[gvma] = (sname, td)

    gaddr_structs = {}
    for gvma, votes in sorted(gaddr_votes.items()):
        sname = f"_GObj_{gvma:08x}"
        td, _ = _build_struct_typedef(sname, votes, min_fields=2, max_off=0x30000)
        if td:
            gaddr_structs[gvma] = (sname, td)

    return {
        "sub_structs": sub_structs,
        "arg_structs": arg_structs,
        "gptr_structs": gptr_structs,
        "gaddr_structs": gaddr_structs,
        "raw_arg_votes": {k: dict(v) for k, v in arg_votes.items()},
        "raw_sub_votes": {k: dict(v) for k, v in sub_votes.items()},
        "raw_gptr_votes": {k: dict(v) for k, v in gptr_votes.items()},
        "raw_gaddr_votes": {k: dict(v) for k, v in gaddr_votes.items()},
    }


def _build_global_unified_inferred(fn_vma: int, local_inf: dict, gdb: dict, s_txt: str) -> dict:
    """Enrich per-function inferred struct layouts with whole-program zero-peeking votes from `gdb`.
    - Arg structs & nested sub-pointers use unified interprocedural cluster votes (resolves exact
      signedness, 16-bit vs 32-bit widths, and nested `arg0->f_234` sub-structs up to 0x4000!).
    - Global structs (`D_800c76b0`, etc.) fold whole-game `flat_addr_votes` at every local offset.
    - Stride-iterated global arrays (e.g. `D_801310fc` stride 4) are emitted as arrays of stride-sized
      structs (`extern _GArr_... D_...[];`) instead of a monolithic struct!
    """
    sub_structs = []
    sub_ptr_by_arg = defaultdict(dict)
    arg_structs = {}

    raw_arg = local_inf.get("raw_arg_votes", {})
    raw_sub = local_inf.get("raw_sub_votes", {})
    for aidx, loc_v in sorted(raw_arg.items()):
        loc_offs = set(loc_v.keys())
        uni_v, uni_subs = gsd.get_unified_arg_votes(gdb, fn_vma, aidx, local_offsets=loc_offs)
        merged = defaultdict(Counter)
        for off, ctr in loc_v.items():
            merged[off].update(ctr)
        for off, ctr in uni_v.items():
            merged[off].update(ctr)
        # Merge nested sub-structs (both locally observed AND whole-cluster unified!)
        sub_offs = {off1 for (ai, off1) in raw_sub if ai == aidx} | set(uni_subs.keys())
        for off1 in sorted(sub_offs):
            if off1 not in merged:
                continue
            loc_sv = raw_sub.get((aidx, off1), {})
            uni_sv = uni_subs.get(off1, {})
            sv_merged = defaultdict(Counter)
            want_sub_offs = set(loc_sv.keys()) if loc_sv else set(uni_sv.keys())
            for o2 in want_sub_offs:
                if o2 in loc_sv: sv_merged[o2].update(loc_sv[o2])
                if o2 in uni_sv: sv_merged[o2].update(uni_sv[o2])
            sname = f"_Sub_{aidx}_{off1:x}"
            td, _ = _build_struct_typedef(sname, sv_merged, min_fields=1, max_off=0x4000)
            if td:
                sub_structs.append((sname, td))
                sub_ptr_by_arg[aidx][off1] = sname

        sname = f"_Arg_{aidx}"
        td, _ = _build_struct_typedef(sname, merged, min_fields=2, max_off=0x4000, sub_ptr_map=sub_ptr_by_arg.get(aidx))
        if td:
            arg_structs[aidx] = (sname, td)

    gptr_structs = {}
    for gvma, loc_v in sorted(local_inf.get("raw_gptr_votes", {}).items()):
        uni_v = gsd.get_unified_global_votes(gdb, gvma, is_ptr=True, local_offsets=set(loc_v.keys()))
        merged = defaultdict(Counter)
        for off, ctr in loc_v.items(): merged[off].update(ctr)
        for off, ctr in uni_v.items(): merged[off].update(ctr)
        sname = f"_GPtr_{gvma:08x}"
        td, _ = _build_struct_typedef(sname, merged, min_fields=2, max_off=0x4000)
        if td:
            gptr_structs[gvma] = (sname, td)

    gaddr_structs = {}
    garr_decls = {}  # gvma -> (elem_sname, typedef_str)
    garr_strides = gdb.get("global_array_stride", {})

    # Collect all global address accesses including explicit `D_XXXXXXXX + 0xOFF` in `.s`!
    raw_gaddr = defaultdict(lambda: defaultdict(Counter))
    for gvma, loc_v in local_inf.get("raw_gaddr_votes", {}).items():
        for off, ctr in loc_v.items():
            raw_gaddr[gvma][off].update(ctr)
    # Also scan `.s` directly for `D_XXXXXXXX + 0xOFF` (catches split-address `D_800c76b0 + 0x19AA8`!)
    for m_off in re.finditer(r"\b(?:ovl\d+_)?D_([0-9a-f]{8})\s*\+\s*(0x[0-9a-fA-F]+|\d+)", s_txt):
        gv = int(m_off.group(1), 16)
        ov = int(m_off.group(2), 0)
        if 0 <= ov <= 0x30000 and ov not in raw_gaddr[gv]:
            fv = gdb.get("flat_addr_votes", {}).get((gv + ov) & 0xFFFFFFFF)
            if fv:
                raw_gaddr[gv][ov].update(fv)

    for gvma, loc_v in sorted(raw_gaddr.items()):
        if gvma in garr_strides:
            # Stride-iterated global array (e.g. D_801310fc stride 4 -> `extern _GArr_... D_...[];`)!
            stride = garr_strides[gvma]
            elem_votes = defaultdict(Counter)
            for off, ctr in gdb.get("gaddr_votes", {}).get(gvma, {}).items():
                if 0 <= off < stride:
                    elem_votes[off].update(ctr)
            sname = f"_GArr_{gvma:08x}"
            td, cur_sz = _build_struct_typedef(sname, elem_votes, min_fields=1, max_off=stride)
            if td and cur_sz <= stride:
                if cur_sz < stride:
                    td = td.replace(f"\n}} {sname};", f"\n    u8 _tail[{stride - cur_sz}];\n}} {sname};")
                garr_decls[gvma] = (sname, td)
            continue

        uni_v = gsd.get_unified_global_votes(gdb, gvma, is_ptr=False, local_offsets=set(loc_v.keys()))
        merged = defaultdict(Counter)
        for off, ctr in loc_v.items(): merged[off].update(ctr)
        for off, ctr in uni_v.items(): merged[off].update(ctr)
        sname = f"_GObj_{gvma:08x}"
        td, _ = _build_struct_typedef(sname, merged, min_fields=1 if gvma == 0x800c76b0 else 2, max_off=0x30000)
        if td:
            gaddr_structs[gvma] = (sname, td)

    return {
        "sub_structs": sub_structs,
        "arg_structs": arg_structs,
        "gptr_structs": gptr_structs,
        "gaddr_structs": gaddr_structs,
        "garr_decls": garr_decls,
    }


def _find_asm_path(fn_name: str, group: str) -> str:
    p = bo.DECOMP_DIR / "build" / f"m2c_{group}" / "m2c_asm" / f"{fn_name}.s"
    return str(p) if p.exists() else ""


def _expand_m2c_macros(code: str) -> str:
    """Cleanly expand m2c M2C_FIELD / M2C_BITWISE macros if emitted."""
    # Reuse re2_m2c_batch's exact macro expander when available
    try:
        import re2_m2c_batch as rmb
        code = rmb._expand_m2c_field(code)
        code = rmb._fix_uncast_scalar_derefs(code)
    except Exception:
        pass
    return code


def run_m2c_with_inferred_context(
    vma: int,
    size: int,
    sec: str,
    fn_name: str,
    tmp_dir: str = None,
    timeout_s: float = 6.0,
) -> list:
    """Run native `m2c` with zero-peeking inferred structs + exact callee ABI prototypes.

    Returns a list of `(tag, standalone_c)` candidates (typically 1..2: `--stack-structs` and `--synth-structs`).
    """
    if not (os.path.exists(M2C_PYTHON) and os.path.exists(M2C_PY)):
        return []
    group = bo.group_from_section(sec)
    s_path = _find_asm_path(fn_name, group)
    if not s_path:
        return []

    words = bo.get_retail_words(vma, size, sec)
    abi_db = bo.get_zero_peek_abi_db(group)
    s_txt = open(s_path, errors="ignore").read()
    # Extract known global data symbol VMAs directly from the function's .s disassembly (100% zero-peeking!)
    known_gaddrs = [int(h, 16) for h in re.findall(r"\b(?:ovl\d+_)?D_([0-9a-f]{8})\b", s_txt)]
    local_inf = infer_fn_arg_structs(words, fn_name, known_gaddrs=known_gaddrs)
    try:
        gdb = gsd.build_global_struct_db(group)
        global_inf = _build_global_unified_inferred(vma, local_inf, gdb, s_txt)
    except Exception:
        global_inf = None

    # Collect referenced external symbols from .s file (include overlay functions `ovlXX_801xxxxx`!)
    sym_refs = set(re.findall(r"\b((?:ovl\d+_|func_|D_|ovl\d+_D_)[0-9a-f]{8}|os[A-Z]\w+|synth\w+)\b", s_txt))
    sym_refs.discard(fn_name)

    prim_hdr = (
        "typedef unsigned char u8;\n"
        "typedef signed char s8;\n"
        "typedef unsigned short u16;\n"
        "typedef short s16;\n"
        "typedef unsigned int u32;\n"
        "typedef int s32;\n"
        "typedef unsigned long long u64;\n"
        "typedef long long s64;\n"
        "typedef float f32;\n"
        "typedef double f64;\n"
    )
    ovl_pref = symdb.GROUPS[group]["ovl_prefix"]
    own_abi = abi_db.get(fn_name, {})
    own_ret = own_abi.get("ret", "s32")
    void_flag = ["--void"] if own_ret == "void" else []

    def _build_ctx_files(inf: dict):
        ctx_lines = [prim_hdr]
        for _, td in inf.get("sub_structs", []):
            ctx_lines.append(td)
        for _, (_, td) in sorted(inf.get("arg_structs", {}).items()):
            ctx_lines.append(td)
        for _, (_, td) in sorted(inf.get("gptr_structs", {}).items()):
            ctx_lines.append(td)
        for _, (_, td) in sorted(inf.get("gaddr_structs", {}).items()):
            ctx_lines.append(td)
        for _, (_, td) in sorted(inf.get("garr_decls", {}).items()):
            ctx_lines.append(td)

        declared_syms = set()
        for gvma, (sname, _) in sorted(inf.get("gptr_structs", {}).items()):
            gnm = f"D_{gvma:08x}" if gvma < symdb.OVL_VMA_START else f"{ovl_pref}D_{gvma:08x}"
            ctx_lines.append(f"extern {sname} *{gnm};")
            declared_syms.add(gnm)
        for gvma, (sname, _) in sorted(inf.get("garr_decls", {}).items()):
            gnm = f"D_{gvma:08x}" if gvma < symdb.OVL_VMA_START else f"{ovl_pref}D_{gvma:08x}"
            if gnm not in declared_syms:
                ctx_lines.append(f"extern {sname} {gnm}[];")
                declared_syms.add(gnm)
        for gvma, (sname, _) in sorted(inf.get("gaddr_structs", {}).items()):
            gnm = f"D_{gvma:08x}" if gvma < symdb.OVL_VMA_START else f"{ovl_pref}D_{gvma:08x}"
            if gnm not in declared_syms:
                ctx_lines.append(f"extern {sname} {gnm};")
                declared_syms.add(gnm)

        for sym in sorted(sym_refs):
            if sym in declared_syms:
                continue
            if sym in abi_db:
                info = abi_db[sym]
                ret = info["ret"]
                params = info.get("params") or []
                # Only emit explicit param types in m2c --context when float args (`f32`/`f64`) are present;
                # for pure-integer callees, K&R `extern ret sym();` keeps exact return type while ensuring
                # m2c NEVER drops unused integer dummy args at call sites (fixes ovl22_80164480 & dozens more)!
                pstr = ", ".join(params) if any(t in ("f32", "f64") for t in params) else ""
                ctx_lines.append(f"extern {ret} {sym}({pstr});")
                declared_syms.add(sym)
            elif "_D_" in sym or sym.startswith("D_"):
                ctx_lines.append(f"extern s32 {sym};")
                declared_syms.add(sym)

        own_params = list(own_abi.get("params") or [])
        max_aidx = max(inf.get("arg_structs", {}).keys(), default=-1)
        while len(own_params) <= max_aidx:
            own_params.append("s32")
        typed_params = []
        for k, pt in enumerate(own_params):
            if k in inf.get("arg_structs", {}):
                typed_params.append(f"{inf['arg_structs'][k][0]} *arg{k}")
            else:
                typed_params.append(f"{pt} arg{k}")
        own_pstr = ", ".join(typed_params) if typed_params else "void"
        ctx_lines.append(f"{own_ret} {fn_name}({own_pstr});")
        ctx_text = "\n".join(ctx_lines) + "\n"
        standalone_hdr = "\n".join(ctx_lines[:-1]) + "\n#ifndef NULL\n#define NULL ((void *)0)\n#endif\n\n"
        return ctx_text, standalone_hdr, declared_syms

    own_td = None
    if tmp_dir is None:
        own_td = tempfile.TemporaryDirectory(prefix=f"irm2c_{fn_name}_")
        tmp_dir = own_td.name

    # Build candidate arms: whole-program unified DB first (v6), plus per-function local fallback!
    arm_specs = []
    if global_inf is not None:
        arm_specs.append(("ir_m2c_g_stk", global_inf, ["--stack-structs", "--globals", "none", *void_flag]))
        arm_specs.append(("ir_m2c_g_base", global_inf, ["--no-unk-inference", "--globals", "none", *void_flag]))
    arm_specs.append(("ir_m2c_stk", local_inf, ["--stack-structs", "--globals", "none", *void_flag]))

    out = []
    seen = set()
    ctx_cache = {}
    for tag, inf_obj, flags in arm_specs:
        cid = id(inf_obj)
        if cid not in ctx_cache:
            ctx_text, standalone_hdr, declared_syms = _build_ctx_files(inf_obj)
            ctx_path = os.path.join(tmp_dir, f"{fn_name}_ctx_{len(ctx_cache)}.c")
            with open(ctx_path, "w") as f:
                f.write(ctx_text)
            ctx_cache[cid] = (ctx_path, standalone_hdr, declared_syms)
        ctx_path, standalone_hdr, declared_syms = ctx_cache[cid]
        cmd = [M2C_PYTHON, M2C_PY, "--target", "mips-gcc-c", "--valid-syntax", "--no-cache", *flags, "--context", ctx_path, s_path]
        try:
            r = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout_s)
        except subprocess.TimeoutExpired:
            continue
        if r.returncode != 0 or not r.stdout.strip():
            continue
        body_c = _expand_m2c_macros(r.stdout)
        # Sanitize any m2c placeholder types (`? sp10;` -> `s32 sp10;`, `M2C_UNK` -> `s32`)
        body_c = re.sub(r"^([ \t]*)\?\s+", r"\1s32 ", body_c, flags=re.M)
        body_c = re.sub(r"\bM2C_UNK\b", "s32", body_c)
        cleaned_lines = []
        for ln in body_c.splitlines():
            sm = re.match(r"^\s*extern\s+[^;\n]*?\b([A-Za-z_]\w*)\s*(?:\([^;\n]*\)|\[[^\]]*\])?\s*;\s*$", ln)
            if sm and sm.group(1) in declared_syms:
                continue
            if ln.strip().startswith("typedef ") and any(tok in ln for tok in ("u8;", "s8;", "u16;", "s16;", "u32;", "s32;", "f32;", "f64;")):
                continue
            cleaned_lines.append(ln)
        full_c = standalone_hdr + "\n".join(cleaned_lines) + "\n"
        if full_c not in seen:
            seen.add(full_c)
            out.append((tag, full_c))

    if own_td is not None:
        own_td.cleanup()
    return out


if __name__ == "__main__":
    # Smoke-test Tier A0 native m2c re-decompilation on ovl02_8017b8f4, func_80052e58, ovl22_80164480, func_80036a30!
    import tempfile
    tests = [
        (".ovl02.text",  0x8017b8f4, 152, "ovl02_8017b8f4"),
        (".ovl01.text1", 0x80052e58, 148, "func_80052e58"),
        (".ovl22.text",  0x80164480, 376, "ovl22_80164480"),
        (".ovl01.text1", 0x80036a30, 252, "func_80036a30"),
        (".ovl14.text",  0x80162ac8, 220, "ovl14_80162ac8"),
    ]
    with tempfile.TemporaryDirectory() as td:
        for sec, vma, sz, nm in tests:
            cands = run_m2c_with_inferred_context(vma, sz, sec, nm, tmp_dir=td)
            print(f"\n=== {nm} ({sz}B): {len(cands)} IR-m2c candidates ===")
            for tag, code in cands:
                cp, op = f"{td}/{nm}_{tag}.c", f"{td}/{nm}_{tag}.o"
                open(cp, "w").write(code)
                ev = bo.eval_candidate_zero_peek(vma, sz, cp, op, "gcc281_o2_asn64", sec)
                print(f"  {tag:14s}: ok={ev.get('ok')} dw={ev.get('dw')} op={ev.get('op_dw')} al={ev.get('aligned_dw')} szd={ev.get('size_diff')}")
                if not ev.get("ok"):
                    print("    err:", (ev.get("error") or "")[-200:])
