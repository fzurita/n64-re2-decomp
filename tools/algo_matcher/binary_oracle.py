#!/usr/bin/env python3
"""binary_oracle.py — Zero-peeking binary static analyzer & fast MIPS diff classifier.

Reads ONLY the ROM/extracted segment binaries + config/functions.json + config/segments.json
(NEVER reads decomp/src/matching/ or ground-truth matched C!).

Provides:
  - Fast pure-Python MIPS instruction decoding & register/opcode classification
  - Auto-profile fingerprinting (gcc281_o2_asn64 vs nofix4300 vs uchar vs kmc)
  - Exact retail vs compiled stack-frame delta computation
  - Zero-peeking whole-program interprocedural ABI inference (callee ret-type + arg-types,
    combining callee live-in/return-write AND caller-reads-$v0/$f0 evidence)
  - Exact retail .rodata float/double constant locator & @rodata_f32/@rodata_f64 synthesis
  - Structural diff classifier (regalloc-only perm map, sched swap, addu commute, sign/width,
    branch-likely/delay-slot, frame delta, missing mul.s nop)
"""
import json
import os
import pathlib
import re
import struct
import sys
from collections import Counter, defaultdict

REPO_ROOT = pathlib.Path(__file__).resolve().parents[2]
DECOMP_DIR = REPO_ROOT / "decomp"
DECOMP_TOOLS = DECOMP_DIR / "tools"
MKIT_DIR = DECOMP_TOOLS / "matching_kit"
for _p in (str(DECOMP_TOOLS), str(MKIT_DIR)):
    if _p not in sys.path:
        sys.path.insert(0, _p)

os.environ.setdefault("IJIM_TOOLCHAIN_DIR", str(REPO_ROOT / ".toolchain"))

import exact_dw as edw
import port_from_ijim as pfi
import re2_symdb as symdb
import sn64_cc_wrap as scw

GPR_NAMES = [
    "$zero", "$at", "$v0", "$v1", "$a0", "$a1", "$a2", "$a3",
    "$t0", "$t1", "$t2", "$t3", "$t4", "$t5", "$t6", "$t7",
    "$s0", "$s1", "$s2", "$s3", "$s4", "$s5", "$s6", "$s7",
    "$t8", "$t9", "$k0", "$k1", "$gp", "$sp", "$fp", "$ra",
]


def _s16(v: int) -> int:
    return v - 0x10000 if (v & 0x8000) else v


def decode_mips_word(w: int) -> dict:
    """Lightweight, zero-dependency MIPS-I/II/III instruction decoder for diff classification."""
    if w == 0:
        return {"mnem": "nop", "op": 0, "fn": 0, "rs": 0, "rt": 0, "rd": 0, "imm": 0, "simm": 0, "sh": 0, "is_fp": False}
    op = (w >> 26) & 0x3F
    rs = (w >> 21) & 0x1F
    rt = (w >> 16) & 0x1F
    rd = (w >> 11) & 0x1F
    sh = (w >> 6) & 0x1F
    fn = w & 0x3F
    imm = w & 0xFFFF
    simm = _s16(imm)
    mnem = f"op_{op:02x}"
    is_fp = False

    if op == 0:
        sp = {
            0x00: "sll", 0x02: "srl", 0x03: "sra", 0x04: "sllv", 0x06: "srlv", 0x07: "srav",
            0x08: "jr", 0x09: "jalr", 0x0C: "syscall", 0x0D: "break",
            0x10: "mfhi", 0x11: "mthi", 0x12: "mflo", 0x13: "mtlo",
            0x18: "mult", 0x19: "multu", 0x1A: "div", 0x1B: "divu",
            0x20: "add", 0x21: "addu", 0x22: "sub", 0x23: "subu",
            0x24: "and", 0x25: "or", 0x26: "xor", 0x27: "nor",
            0x2A: "slt", 0x2B: "sltu", 0x2D: "daddu",
        }
        mnem = sp.get(fn, f"sp_{fn:02x}")
    elif op == 1:
        ri = {0: "bltz", 1: "bgez", 2: "bltzl", 3: "bgezl", 16: "bltzal", 17: "bgezal"}
        mnem = ri.get(rt, f"ri_{rt:02x}")
    elif op == 0x11:
        is_fp = True
        if rs == 0: mnem = "mfc1"
        elif rs == 2: mnem = "cfc1"
        elif rs == 4: mnem = "mtc1"
        elif rs == 6: mnem = "ctc1"
        elif rs == 8:
            mnem = {0: "bc1f", 1: "bc1t", 2: "bc1fl", 3: "bc1tl"}.get(rt & 3, "bc1")
        elif rs in (16, 17, 20, 21):
            suf = {16: "s", 17: "d", 20: "w", 21: "l"}[rs]
            fp = {
                0x00: "add", 0x01: "sub", 0x02: "mul", 0x03: "div", 0x04: "sqrt",
                0x05: "abs", 0x06: "mov", 0x07: "neg",
                0x0C: "round.w", 0x0D: "trunc.w", 0x0E: "ceil.w", 0x0F: "floor.w",
                0x20: "cvt.s", 0x21: "cvt.d", 0x24: "cvt.w",
                0x32: "c.eq", 0x3C: "c.lt", 0x3E: "c.le",
            }
            mnem = f"{fp.get(fn, f'fp_{fn:02x}')}.{suf}"
    else:
        im = {
            0x02: "j", 0x03: "jal", 0x04: "beq", 0x05: "bne", 0x06: "blez", 0x07: "bgtz",
            0x08: "addi", 0x09: "addiu", 0x0A: "slti", 0x0B: "sltiu",
            0x0C: "andi", 0x0D: "ori", 0x0E: "xori", 0x0F: "lui",
            0x14: "beql", 0x15: "bnel", 0x16: "blezl", 0x17: "bgtzl",
            0x20: "lb", 0x21: "lh", 0x22: "lwl", 0x23: "lw", 0x24: "lbu", 0x25: "lhu", 0x26: "lwr",
            0x28: "sb", 0x29: "sh", 0x2A: "swl", 0x2B: "sw", 0x2E: "swr",
            0x31: "lwc1", 0x35: "ldc1", 0x39: "swc1", 0x3D: "sdc1",
        }
        mnem = im.get(op, f"op_{op:02x}")
    return {"mnem": mnem, "op": op, "fn": fn, "rs": rs, "rt": rt, "rd": rd, "sh": sh, "imm": imm, "simm": simm, "is_fp": is_fp}


def get_retail_words(vma: int, size: int, sec: str) -> list:
    seg_bytes, seg_base = edw._load_seg(sec)
    off = vma - seg_base
    raw = seg_bytes[off : off + size]
    return list(struct.unpack(f">{len(raw) // 4}I", raw))


def extract_frame_size(words: list) -> int:
    """Return stack frame size N from prologue `addiu $sp, $sp, -N`, or 0 if frameless."""
    for w in words[:12]:
        op = (w >> 26) & 0x3F
        rs = (w >> 21) & 0x1F
        rt = (w >> 16) & 0x1F
        if op == 0x09 and rs == 29 and rt == 29:
            simm = _s16(w & 0xFFFF)
            if simm < 0:
                return -simm
    return 0


def fingerprint_profiles(words: list, sec: str = ".ovl01.text1") -> dict:
    """Static binary fingerprinting of compiler profile hints and FPU intrinsics."""
    n = len(words)
    mul_s = 0
    mul_s_nop = 0
    has_sqrt_s = False
    has_abs_s = False
    kmc_epilogue = False
    lbu_cnt = 0
    lb_cnt = 0

    for i, w in enumerate(words):
        d = decode_mips_word(w)
        m = d["mnem"]
        if m == "mul.s":
            mul_s += 1
            if i + 1 < n and words[i + 1] == 0:
                mul_s_nop += 1
        elif m == "sqrt.s":
            has_sqrt_s = True
        elif m == "abs.s":
            has_abs_s = True
        elif m == "lbu":
            lbu_cnt += 1
        elif m == "lb":
            lb_cnt += 1
        # KMC epilogue: addiu $sp, $sp, +N ; jr $ra ; nop
        if m == "jr" and d["rs"] == 31 and i > 0 and i + 1 < n:
            prev = decode_mips_word(words[i - 1])
            nxt = words[i + 1]
            if prev["mnem"] == "addiu" and prev["rs"] == 29 and prev["rt"] == 29 and prev["simm"] > 0 and nxt == 0:
                kmc_epilogue = True

    # Ordered list of best profiles to try
    profiles = []
    if kmc_epilogue and sec == ".boot.text":
        profiles.extend(["kmc_o3_libultra", "kmc_o2_asn64", "gcc281_o2_asn64"])
    else:
        if mul_s > 0 and mul_s_nop == 0:
            profiles.append("gcc281_o2_nofix4300_asn64")
            profiles.append("gcc281_o2_asn64")
        elif mul_s > 0 and mul_s_nop < mul_s:
            profiles.append("gcc281_o2_asn64")
            profiles.append("gcc281_o2_nofix4300_asn64")
        else:
            profiles.append("gcc281_o2_asn64")
            profiles.append("gcc281_o2_nofix4300_asn64")
        if lbu_cnt > 0 and lb_cnt == 0:
            profiles.append("gcc281_o2_uchar_asn64")

    return {
        "profiles": profiles,
        "mul_s": mul_s,
        "mul_s_nop": mul_s_nop,
        "has_sqrt_s": has_sqrt_s,
        "has_abs_s": has_abs_s,
        "kmc_epilogue": kmc_epilogue,
        "frame_size": extract_frame_size(words),
    }


def detect_retail_rodata_floats(vma: int, words: list, group: str) -> dict:
    """Locate .rodata float/double symbols referenced by `lui r, hi ; lwc1/ldc1 f, lo(r)` in retail code."""
    vmem, _ = symdb.load_group_vmem(group)
    hi_map = {}
    hits = []  # ordered list of (kind, vma, hex_bits, sym_name)
    for i, w in enumerate(words):
        d = decode_mips_word(w)
        m = d["mnem"]
        if m == "lui":
            hi_map[d["rt"]] = d["imm"]
        elif m in ("lwc1", "ldc1") and d["rs"] in hi_map:
            addr = ((hi_map[d["rs"]] << 16) + d["simm"]) & 0xFFFFFFFF
            if symdb.is_ro_data_vma(addr, group):
                try:
                    foff = symdb.vma_to_foff(addr, group)
                except ValueError:
                    continue
                if m == "lwc1":
                    bits = struct.unpack(">I", vmem[foff : foff + 4])[0]
                    sym = f"D_{addr:08x}" if addr < symdb.OVL_VMA_START else f"{symdb.GROUPS[group]['ovl_prefix']}D_{addr:08x}"
                    hits.append(("f32", addr, bits, sym))
                else:
                    bits = struct.unpack(">Q", vmem[foff : foff + 8])[0]
                    sym = f"D_{addr:08x}" if addr < symdb.OVL_VMA_START else f"{symdb.GROUPS[group]['ovl_prefix']}D_{addr:08x}"
                    hits.append(("f64", addr, bits, sym))
        elif m in ("jal", "j", "jr", "jalr"):
            hi_map.clear()
        elif d["op"] == 0 and d["rd"] != 0:
            hi_map.pop(d["rd"], None)
        elif d["op"] in (8, 9, 10, 11, 12, 13, 14, 0x20, 0x21, 0x23, 0x24, 0x25):
            hi_map.pop(d["rt"], None)

    if not hits:
        return {"hits": [], "ro_vma": None, "ro_size": 0, "directive": ""}

    # Build @rodata_f32 / @rodata_f64 directives preserving duplicate order (RS-1)
    by_f32 = defaultdict(list)
    by_f64 = defaultdict(list)
    for kind, addr, bits, sym in hits:
        if kind == "f32":
            if sym not in by_f32[bits]:
                by_f32[bits].append(sym)
        else:
            if sym not in by_f64[bits]:
                by_f64[bits].append(sym)

    parts = []
    if by_f32:
        items = [f"0x{bits:08x}={','.join(syms)}" for bits, syms in by_f32.items()]
        parts.append(f"/* @rodata_f32 {' '.join(items)} */")
    if by_f64:
        items = [f"0x{bits:016x}={','.join(syms)}" for bits, syms in by_f64.items()]
        parts.append(f"/* @rodata_f64 {' '.join(items)} */")

    min_addr = min(h[1] for h in hits)
    max_end = max(h[1] + (4 if h[0] == "f32" else 8) for h in hits)
    return {
        "hits": hits,
        "ro_vma": min_addr,
        "ro_size": max_end - min_addr,
        "directive": "\n".join(parts),
    }


# ---------------------------------------------------------------------------
# Zero-peeking whole-program ABI inference (callee live-in/ret + caller reads-$v0)
# ---------------------------------------------------------------------------
_ABI_CACHE = {}


def _analyze_callee_return_and_args(vma: int, words: list, fn_vmas: set) -> dict:
    """Analyze a single function's raw MIPS for strict arg count/types and return value."""
    nw = len(words)
    if nw == 0:
        return {"ret": "void", "ret_certain": True, "params": [], "calls": [], "caller_reads_ret": {}}

    # Track calls and whether caller immediately reads $v0/$f0 after each jal
    calls = []
    caller_reads_ret = {}  # tgt_vma -> set of {"v0", "f0"}
    frame_sz = extract_frame_size(words)

    # Check if $v0 or $f0 is written anywhere (and specifically live reaching a jr $ra)
    writes_v0 = False
    writes_f0 = None
    last_write_before_ret_v0 = False
    last_write_before_ret_f0 = None
    max_stack_arg = -1

    # Track arg reg reads before first write (simple forward pass over entry block + CFG fallback)
    def_g = set()
    use_g = set()
    def_f = set()
    use_f = {}
    # Walk entry BB up to first branch/call for high-confidence arg detection, plus full CFG
    for i, w in enumerate(words):
        d = decode_mips_word(w)
        rg, wg, _ = symdb.insn_gpr_effects(w)
        rf, wf, _ = symdb.insn_fpr_effects(w)

        if 2 in wg:
            writes_v0 = True
        if 0 in wf:
            writes_f0 = "f64" if wf[0] == "d" else "f32"

        # Stack args (5th+ args at frame_sz + 16 + 4*k)
        if d["rs"] == 29 and d["op"] in (0x20, 0x21, 0x23, 0x24, 0x25, 0x31, 0x35):
            arg_off = d["simm"] - frame_sz - 16
            if 0 <= arg_off < 48:
                k = arg_off // 4
                if k > max_stack_arg:
                    max_stack_arg = k

        # Check calls & whether caller uses $v0/$f0 after the call
        if d["mnem"] == "jal":
            tgt = ((vma + 4 * i) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            if tgt in fn_vmas:
                calls.append(tgt)
                # Scan up to 12 insns after delay slot to see if $v0 or $f0 is read before overwritten
                v0_clob = f0_clob = False
                for j in range(i + 2, min(nw, i + 14)):
                    wj = words[j]
                    dj = decode_mips_word(wj)
                    rgj, wgj, _ = symdb.insn_gpr_effects(wj)
                    rfj, wfj, _ = symdb.insn_fpr_effects(wj)
                    if not v0_clob and 2 in rgj:
                        caller_reads_ret.setdefault(tgt, set()).add("v0")
                    if not f0_clob and 0 in rfj:
                        caller_reads_ret.setdefault(tgt, set()).add("f0")
                    if 2 in wgj:
                        v0_clob = True
                    if 0 in wfj:
                        f0_clob = True
                    if dj["mnem"] in ("jal", "jalr", "jr", "j"):
                        break

        # Check if jr $ra has a recent write to $v0/$f0 in its delay slot or preceding 6 insns
        if d["mnem"] == "jr" and d["rs"] == 31:
            # Delay slot first
            win = []
            if i + 1 < nw:
                win.append(words[i + 1])
            for j in range(i - 1, max(-1, i - 10), -1):
                wj = words[j]
                dj = decode_mips_word(wj)
                win.append(wj)
                if dj["mnem"] in ("jal", "jalr", "jr"):
                    break
            for wj in win:
                _, wgj, _ = symdb.insn_gpr_effects(wj)
                _, wfj, _ = symdb.insn_fpr_effects(wj)
                if 2 in wgj:
                    last_write_before_ret_v0 = True
                if 0 in wfj:
                    last_write_before_ret_f0 = "f64" if wfj[0] == "d" else "f32"

    # Use symdb's CFG liveness helper for exact entry live-in arg regs
    _, _, live_g, live_f, stack_cnt, _ = symdb._cfg_liveness_and_calls(vma, words, {v: f"f_{v:x}" for v in fn_vmas})

    # Reconstruct O32 parameter list
    params = []
    if stack_cnt > 0 or max_stack_arg >= 0:
        n_reg_args = 4
        n_stack = max(stack_cnt, max_stack_arg + 1)
    else:
        max_g = max((r - 4 for r in live_g if 4 <= r <= 7), default=-1)
        max_f = -1
        if 14 in live_f:
            max_f = 1
        elif 12 in live_f:
            max_f = 0
        n_reg_args = max(max_g + 1, max_f + 1, 0)
        n_stack = 0

    if 12 in live_f and 4 not in live_g:
        params.append("f64" if live_f[12] == "d" else "f32")
        if 14 in live_f and 5 not in live_g:
            params.append("f64" if live_f[14] == "d" else "f32")
            start = 2
        else:
            start = 1
        for k in range(start, n_reg_args):
            params.append("s32")
    else:
        for k in range(n_reg_args):
            params.append("s32")
    for _ in range(n_stack):
        params.append("s32")

    # Initial return type from callee alone
    if last_write_before_ret_f0:
        ret = last_write_before_ret_f0
    elif last_write_before_ret_v0:
        ret = "s32"
    elif writes_f0:
        ret = writes_f0
    elif writes_v0:
        ret = "s32_maybe"
    else:
        ret = "void"

    return {
        "ret": ret,
        "writes_v0": writes_v0,
        "writes_f0": writes_f0,
        "params": params,
        "calls": calls,
        "caller_reads_ret": caller_reads_ret,
    }


def get_zero_peek_abi_db(group: str) -> dict:
    """Build (and cache) zero-peeking interprocedural ABI database for group + resident boot/ovl01.

    Combines callee binary analysis with ALL callers' $v0/$f0 usage across boot + ovl01 + group:
      - If a function is called >= 1 times and ZERO callers ever read $v0 or $f0, its return
        type is downgraded from `s32`/`s32_maybe` to `void` (with `ret_ambiguous=True` if callee
        wrote $v0, so Tier A/C can test both `void` and `s32` cleanly!).
      - If ANY caller reads $f0 -> `f32`/`f64`.
      - If ANY caller reads $v0 -> `s32` (high confidence).
    """
    if group in _ABI_CACHE:
        return _ABI_CACHE[group]

    fn_cat = json.loads((DECOMP_DIR / "config" / "functions.json").read_text())["functions"]
    active_blobs = {"boot", "ovl01", group}
    funcs = [f for f in fn_cat if f["blob"] in active_blobs]
    fn_vmas = {int(f["vma"], 0) for f in funcs}
    name_to_vma = {}
    vma_to_name = {}
    for f in funcs:
        v = int(f["vma"], 0)
        name_to_vma[f["name"]] = v
        vma_to_name[v] = f["name"]

    per_fn = {}
    call_count = Counter()
    caller_ret_reads = defaultdict(set)

    for f in funcs:
        v = int(f["vma"], 0)
        sz = f["size"]
        sec = f["section"]
        try:
            words = get_retail_words(v, sz, sec)
        except Exception:
            continue
        info = _analyze_callee_return_and_args(v, words, fn_vmas)
        per_fn[v] = info
        for tgt in info["calls"]:
            call_count[tgt] += 1
        for tgt, rset in info["caller_reads_ret"].items():
            caller_ret_reads[tgt].update(rset)

    abi_by_name = {}
    for v, info in per_fn.items():
        nm = vma_to_name.get(v)
        if not nm:
            continue
        reads = caller_ret_reads.get(v, set())
        ncalls = call_count.get(v, 0)
        ret_raw = info["ret"]
        alt_ret = None

        if "f0" in reads:
            ret = info["writes_f0"] or "f32"
        elif "v0" in reads:
            ret = "s32"
        elif ncalls >= 1 and not reads:
            # No caller anywhere in the active image uses the return value!
            ret = "void"
            if ret_raw in ("s32", "s32_maybe"):
                alt_ret = "s32"
        else:
            # Never directly called (e.g. indirect fn ptr / entry point)
            if ret_raw == "s32_maybe":
                ret = "void"
                alt_ret = "s32"
            else:
                ret = ret_raw
                if ret == "s32":
                    alt_ret = "void"

        abi_by_name[nm] = {
            "vma": v,
            "name": nm,
            "ret": ret,
            "alt_ret": alt_ret,
            "params": info["params"],
            "callers": ncalls,
            "caller_reads": sorted(reads),
        }

    _ABI_CACHE[group] = abi_by_name
    return abi_by_name


# ---------------------------------------------------------------------------
# Fast structural diff classifier (retail words vs compiled .o words)
# ---------------------------------------------------------------------------
def classify_binary_diff(eval_res: dict) -> dict:
    """Classify the exact mismatch pattern between retail and candidate machine words."""
    if not eval_res.get("ok"):
        return {"kind": "compile_error"}

    ref_b = eval_res["ref_bytes"]
    txt_b = eval_res["text_bytes"]
    ref_w = list(struct.unpack(f">{len(ref_b) // 4}I", ref_b))
    cand_w = list(struct.unpack(f">{len(txt_b) // 4}I", txt_b))
    diffs = eval_res["diffs"]

    ref_frame = extract_frame_size(ref_w)
    cand_frame = extract_frame_size(cand_w)
    frame_delta = ref_frame - cand_frame

    reg_swaps = Counter()     # (cand_reg, ref_reg) -> count
    addu_commutes = []        # diff word indices where addu rd, rs, rt <-> addu rd, rt, rs
    sign_diffs = []           # diff word indices with lb/lbu, lh/lhu, sb/sh, slt/sltu, srl/sra
    branch_likely_diffs = []  # diff word indices with bne/bnel, beq/beql, bgez/bgezl
    sched_swap_pairs = []     # adjacent (i, i+1) where cand[i]==ref[i+1] & cand[i+1]==ref[i]
    mul_nop_diffs = 0
    mem_off_diffs = []        # (idx, cand_off, ref_off)

    SIGN_PAIRS = {
        ("lb", "lbu"), ("lbu", "lb"), ("lh", "lhu"), ("lhu", "lh"),
        ("sb", "sh"), ("sh", "sb"), ("slt", "sltu"), ("sltu", "slt"),
        ("slti", "sltiu"), ("sltiu", "slti"), ("srl", "sra"), ("sra", "srl"),
        ("div", "divu"), ("divu", "div"),
    }
    BL_PAIRS = {
        ("bne", "bnel"), ("bnel", "bne"), ("beq", "beql"), ("beql", "beq"),
        ("bgez", "bgezl"), ("bgezl", "bgez"), ("bltz", "bltzl"), ("bltzl", "bltz"),
        ("blez", "blezl"), ("blezl", "blez"), ("bgtz", "bgtzl"), ("bgtzl", "bgtz"),
        ("bc1t", "bc1tl"), ("bc1tl", "bc1t"), ("bc1f", "bc1fl"), ("bc1fl", "bc1f"),
    }

    diff_set = set(diffs)
    m = min(len(ref_w), len(cand_w))
    for i in diffs:
        if i >= m:
            continue
        dr = decode_mips_word(ref_w[i])
        dc = decode_mips_word(cand_w[i])
        mr, mc = dr["mnem"], dc["mnem"]

        if mr == mc:
            # Same mnemonic! Check operand diffs
            if mr == "addu" and dr["rd"] == dc["rd"] and dr["rs"] == dc["rt"] and dr["rt"] == dc["rs"] and dr["rs"] != dr["rt"]:
                addu_commutes.append(i)
            elif not dr["is_fp"]:
                if dr["op"] == 0:
                    for fld in ("rs", "rt", "rd"):
                        if dc[fld] != dr[fld]:
                            reg_swaps[(dc[fld], dr[fld])] += 1
                else:
                    for fld in ("rs", "rt"):
                        if dc[fld] != dr[fld]:
                            reg_swaps[(dc[fld], dr[fld])] += 1
                    if dc["simm"] != dr["simm"] and mr in ("lw", "sw", "lh", "lhu", "sh", "lb", "lbu", "sb", "lwc1", "swc1"):
                        mem_off_diffs.append((i, dc["simm"], dr["simm"]))
            else:
                # FP registers (encode as 32 + f)
                for fld in ("rd", "rt", "sh"):
                    if dc[fld] != dr[fld]:
                        reg_swaps[(32 + dc[fld], 32 + dr[fld])] += 1
        else:
            if (mc, mr) in SIGN_PAIRS:
                sign_diffs.append((i, mc, mr))
            if (mc, mr) in BL_PAIRS:
                branch_likely_diffs.append((i, mc, mr))
            if (mc == "nop" and i > 0 and decode_mips_word(cand_w[i - 1])["mnem"] == "mul.s") or (
                mr == "nop" and i > 0 and decode_mips_word(ref_w[i - 1])["mnem"] == "mul.s"
            ):
                mul_nop_diffs += 1
            # Adjacent scheduling swap check (within window of 2)
            if i + 1 in diff_set and i + 1 < m:
                if edw.mask_mips_regs(cand_w[i]) == edw.mask_mips_regs(ref_w[i + 1]) and edw.mask_mips_regs(cand_w[i + 1]) == edw.mask_mips_regs(ref_w[i]):
                    sched_swap_pairs.append((i, i + 1))

    return {
        "kind": "ok",
        "dw": eval_res["dw"],
        "op_dw": eval_res["op_dw"],
        "size_diff": eval_res["size_diff"],
        "ref_frame": ref_frame,
        "cand_frame": cand_frame,
        "frame_delta": frame_delta,
        "pure_regalloc": (eval_res["size_diff"] == 0 and eval_res["op_dw"] == 0 and eval_res["dw"] > 0),
        "reg_swaps": reg_swaps.most_common(12),
        "addu_commutes": addu_commutes,
        "sign_diffs": sign_diffs,
        "branch_likely_diffs": branch_likely_diffs,
        "sched_swap_pairs": sched_swap_pairs,
        "mul_nop_diffs": mul_nop_diffs,
        "mem_off_diffs": mem_off_diffs,
    }


def group_from_section(sec: str) -> str:
    if sec.startswith(".boot"):
        return "boot"
    if sec.startswith(".ovl01"):
        return "ovl01"
    m = re.match(r"^\.(ovl\d+)\.", sec)
    return m.group(1) if m else "ovl01"


def eval_candidate_zero_peek(
    vma: int,
    size: int,
    c_path: str,
    o_path: str,
    profile: str,
    sec: str,
    rodata_vma: int = None,
    rodata_size: int = None,
    compute_aligned: bool = True,
    check_hygiene: bool = False,
) -> dict:
    """Wrapper around exact_dw.eval_candidate with zero-peeking retail .rodata verification.

    - If the compiled .o emits 0 bytes of .rodata (e.g., via @rodata_f32 external symbol
      bindings or no literals), rodata_ok is True (unless an explicit non-zero rodata_size
      was mandated AND the source lacks @rodata_ directives).
    - If the compiled .o emits non-empty .rodata (jump tables, floats, strings), verifies
      that the emitted .rodata bytes (modulo R_MIPS_32 relocs) exist in the active group's
      retail data segments (or match explicit rodata_vma if supplied).
    """
    res = edw.eval_candidate(
        vma, size, c_path, o_path=o_path,
        profile=profile, sec=sec,
        rodata_vma=rodata_vma, rodata_size=rodata_size,
        compute_aligned=compute_aligned, check_hygiene=check_hygiene,
    )
    if not res.get("ok"):
        return res

    # Re-check .rodata cleanly without peeking at matched C
    ro_len = res.get("rodata_len", 0)
    if ro_len == 0:
        # 0 emitted .rodata bytes: valid whenever no explicit inline .rodata was required,
        # OR when @rodata_* directives bound floats to external retail symbols.
        if rodata_vma is None:
            res["rodata_ok"] = True
            res["matched_ro_vma"] = None
        else:
            src_head = open(c_path, errors="ignore").read(1024)
            if "@rodata_" in src_head:
                res["rodata_ok"] = True
                res["matched_ro_vma"] = None
        return res

    # Non-empty emitted .rodata: if caller didn't pass rodata_vma, verify against group's retail data segments
    if rodata_vma is None:
        group = group_from_section(sec)
        vmem, _ = symdb.load_group_vmem(group)
        _, secs, _, rels = pfi.parse_elf32_obj(o_path)
        ro_sec_name = ".rodata" if ".rodata" in secs else (".rdata" if ".rdata" in secs else None)
        if ro_sec_name and len(secs[ro_sec_name]["data"]) > 0:
            rb = secs[ro_sec_name]["data"]
            ro_rels = rels.get(ro_sec_name, [])
            rmasks = pfi.build_reloc_mask(len(rb), ro_rels) if len(rb) >= 4 else []
            rhit = None
            for rs in symdb.GROUPS[group]["data_segs"]:
                v0, v1, r0, _ = symdb.seg_bounds(rs, group)
                seg_slice = vmem[r0 : r0 + (v1 - v0)]
                if not ro_rels:
                    # Pure bytes (strings, floats, tables with no relocs — handles any length incl. <4B!)
                    pos = seg_slice.find(rb)
                    if pos != -1:
                        rhit = v0 + pos
                        break
                elif len(rb) % 4 == 0 and all(mk == 0 for mk in rmasks):
                    # Pure R_MIPS_32 jump table! Each word in rb is the local offset inside the function;
                    # retail contains exact relocated addresses (vma + offset)!
                    nw = len(rb) // 4
                    offs = struct.unpack(f">{nw}I", rb)
                    resolved = struct.pack(f">{nw}I", *((vma + o) & 0xFFFFFFFF for o in offs))
                    pos = seg_slice.find(resolved)
                    if pos != -1:
                        rhit = v0 + pos
                        break
                else:
                    hs = pfi.find_text_match(vmem, r0, v1 - v0, rb, rmasks)
                    if hs:
                        rhit = v0 + hs[0]
                        break
            res["rodata_ok"] = (rhit is not None)
            res["matched_ro_vma"] = rhit
    return res


if __name__ == "__main__":
    # Quick smoke test on func_80035c9c and ovl14_801640a0
    abi = get_zero_peek_abi_db("ovl01")
    print(f"Zero-peek ABI DB for ovl01: {len(abi)} functions")
    for fn in ("func_80036290", "func_80036694", "func_80040e58", "func_800424ec", "func_80077d18", "func_80089d54"):
        if fn in abi:
            print(" ", fn, "->", abi[fn])
    w = get_retail_words(0x80035c9c, 288, ".ovl01.text1")
    print("func_80035c9c fingerprint:", fingerprint_profiles(w, ".ovl01.text1"))
    w2 = get_retail_words(0x80048390, 156, ".ovl01.text1")
    print("func_80048390 fingerprint:", fingerprint_profiles(w2, ".ovl01.text1"))
    print("func_80048390 rodata floats:", detect_retail_rodata_floats(0x80048390, w2, "ovl01"))
