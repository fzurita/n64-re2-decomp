#!/usr/bin/env python3
"""tier_a_frontend.py — Tier A Deterministic Static Analysis & m2c Compiler-Inverse Passes.

Zero LLM tokens, zero blind random search. Applies deterministic, compiler-inverse
transformations to an m2c C baseline using only binary_oracle's zero-peeking ROM analysis:

  A1. Auto-profile fingerprinting + FPU intrinsics + retail @rodata_f32/@rodata_f64 binding
  A2. Exact stack-frame delta padding (Levers 8 & 40) + escaped spXX buffer sizing
  A3. Zero-peeking interprocedural callee prototypes & function return-type fixing (Lever 3, RS-3)
  A4. Stack-struct & global aggregate-copy coalescing (&sp10/sp12/sp14 -> typedef struct)
  A5. Overflowing-store & exact load/store width/signedness fixing (Lever 4)
  A6. Automatic typedef struct / union synthesis for base pointers & global structs (TBAA/MEM_IN_STRUCT_P)
  A7. Single-use load un-hoisting, int-to-float cast splitting, comparison flipping, and switch tail-unmerging
"""
import math
import os
import re
import struct
import tempfile
from collections import defaultdict

import binary_oracle as bo
import exact_dw as edw

_TYPE_SIZES = {
    "u8": 1, "s8": 1, "char": 1,
    "u16": 2, "s16": 2, "short": 2,
    "u32": 4, "s32": 4, "int": 4, "f32": 4, "void *": 4, "s32 *": 4, "u32 *": 4,
    "u64": 8, "s64": 8, "f64": 8,
}
_TYPE_ALIGN = {
    "u8": 1, "s8": 1, "char": 1,
    "u16": 2, "s16": 2, "short": 2,
    "u32": 4, "s32": 4, "int": 4, "f32": 4, "void *": 4, "s32 *": 4, "u32 *": 4,
    "u64": 8, "s64": 8, "f64": 8,
}

_EXT_FN_RE = re.compile(
    r"^([ \t]*extern\s+)(void\s*\*|void|s32|u32|int|uint|f32|f64|s16|u16|s8|u8|s64|u64)"
    r"(\s*\*?\s*)([A-Za-z_][A-Za-z0-9_]*)(\s*\([^;\n]*\)\s*;[ \t]*)$",
    flags=re.M,
)


def _score_res(r: dict):
    if not r or not r.get("ok"):
        return (10**9, 10**9, 10**9, 10**9, 10**9)
    ro_pen = 0 if r.get("rodata_ok", True) else 100
    if r["dw"] == 0 and r["size_diff"] == 0 and ro_pen == 0:
        return (0, 0, 0, 0, 0)
    return (r["size_diff"] + ro_pen * 4, r["aligned_dw"], r["op_dw"], r["dw"], ro_pen)


def _is_win(r: dict) -> bool:
    return bool(r and r.get("ok") and r["dw"] == 0 and r["size_diff"] == 0 and r.get("rodata_ok", True))


def _hex_to_f32_lit(val_u32: int):
    if val_u32 == 0:
        return "0.0f"
    if val_u32 == 0x80000000:
        return "-0.0f"
    exp = (val_u32 >> 23) & 0xFF
    if exp == 0 or exp == 0xFF:
        return None
    f = struct.unpack(">f", struct.pack(">I", val_u32))[0]
    if not math.isfinite(f):
        return None
    s = repr(f)
    if "." not in s and "e" not in s and "E" not in s:
        s += ".0"
    if struct.unpack(">I", struct.pack(">f", float(s)))[0] == val_u32:
        return s + "f"
    return None


def _split_top_fn_with_offset(src: str):
    """Split C source into (header, sig_line_with_brace, decl_lines, body_lines, tail, body_line_1idx).

    `body_line_1idx` is the EXACT 1-indexed line number in `src` corresponding to `body_lines[0]`,
    guaranteeing exact STABS PC->C-line to `body_lines[bi]` alignment regardless of blank lines.
    """
    lines = src.splitlines()
    fn_idx = -1
    # Prefer the LAST top-level non-static function definition (skips static inline helpers & struct defs)
    cand_idxs = []
    brace_depth = 0
    for i, ln in enumerate(lines):
        s = ln.strip()
        if brace_depth == 0 and s and not s.startswith(("typedef ", "extern ", "#", "/*", "//", "*", "struct ", "union ", "enum ")):
            if "(" in s and "{" in s and not s.startswith((" ", "\t")):
                cand_idxs.append(i)
            elif "(" in s and ")" in s and not s.endswith(";") and i + 1 < len(lines) and lines[i + 1].strip() == "{":
                cand_idxs.append(i + 1)
        brace_depth += ln.count("{") - ln.count("}")
    if cand_idxs:
        # Pick last non-inline function, else last function
        non_inline = [i for i in cand_idxs if "inline" not in lines[i] and (i == 0 or "inline" not in lines[i - 1])]
        fn_idx = non_inline[-1] if non_inline else cand_idxs[-1]
    if fn_idx == -1:
        return None

    # Find matching closing brace for fn_idx
    depth = 0
    close_idx = -1
    for i in range(fn_idx, len(lines)):
        depth += lines[i].count("{") - lines[i].count("}")
        if depth <= 0 and "}" in lines[i]:
            close_idx = i
            break
    if close_idx <= fn_idx:
        return None

    decl_re = re.compile(
        r"^\s*(?:(?:const|unsigned|signed|struct|union|register)\s+)*[A-Za-z_]\w*"
        r"(?:\s*(?:\*+\s*)?[A-Za-z_]\w*(?:\s*\[[^\]]*\])?(?:\s*,\s*(?:\*+\s*)?[A-Za-z_]\w*(?:\s*\[[^\]]*\])?)*"
        r"|\s*\(\s*\*\s*[A-Za-z_]\w*\s*\)\s*\([^;\n]*\))\s*;\s*$"
    )
    decls = []
    body_start = fn_idx + 1
    for i in range(fn_idx + 1, close_idx):
        s = lines[i].strip()
        if not s:
            body_start = i + 1
            continue
        if decl_re.match(lines[i]) and not s.startswith(("return ", "goto ", "break", "continue")):
            decls.append(lines[i])
            body_start = i + 1
        else:
            break
    return (
        "\n".join(lines[:fn_idx]),
        lines[fn_idx],
        decls,
        lines[body_start:close_idx],
        "\n".join(lines[close_idx:]),
        body_start + 1,  # exact 1-indexed line of body[0]
    )


def _split_top_fn(src: str):
    res = _split_top_fn_with_offset(src)
    return res[:5] if res else None


def _join_top_fn(hdr: str, sig: str, decls: list, body: list, tail: str) -> str:
    parts = []
    if hdr:
        parts.append(hdr)
    parts.append(sig)
    if decls:
        parts.extend(decls)
        parts.append("")
    parts.extend(body)
    parts.append(tail)
    return "\n".join(parts) + "\n"


# ---------------------------------------------------------------------------
# A1: Auto-profile, FPU intrinsics, and .rodata directives
# ---------------------------------------------------------------------------
def _apply_fpu_intrinsics(src: str, fp: dict) -> str:
    if not (fp["has_sqrt_s"] or fp["has_abs_s"]):
        return src
    out = src
    changed = False
    if "f5_fpu_intrinsics.h" not in out:
        if "sqrtf(" in out or "fabsf(" in out or "sqrt(" in out:
            out = '#include "f5_fpu_intrinsics.h"\n' + out
            out = re.sub(r"\bsqrtf\s*\(", "f5_sqrtf(", out)
            out = re.sub(r"\bfabsf\s*\(", "f5_fabsf(", out)
            changed = True
    return out if changed else src


def _apply_rodata_directive(src: str, ro_info: dict) -> str:
    if not ro_info.get("directive") or "@rodata_" in src:
        return src
    return ro_info["directive"] + "\n" + src


# ---------------------------------------------------------------------------
# A2: Exact stack-frame delta padding (Levers 8 & 40)
# ---------------------------------------------------------------------------
def _gen_frame_pad_candidates(src: str, frame_delta: int) -> list:
    parsed = _split_top_fn(src)
    if not parsed:
        return []
    hdr, sig, decls, body, tail = parsed
    body_txt = "\n".join(body)
    cands = []

    # 0) Even when frame_delta == 0, try reordering stack-addressed locals (`&spXX` / `_stk_pad`)
    #    because GCC 2.8.1 lays out stack slots in reverse declaration order (fixes ovl02_8017da9c dw=1!).
    stk_decl_idxs = [
        i for i, d in enumerate(decls)
        if re.search(r"\b(?:sp[0-9A-Fa-f]+|_stk_pad|_stk_[0-9A-Fa-f]+)\b", d)
    ]
    if len(stk_decl_idxs) >= 2:
        for k in range(len(stk_decl_idxs)):
            for m in range(k + 1, len(stk_decl_idxs)):
                ia, ib = stk_decl_idxs[k], stk_decl_idxs[m]
                nd = list(decls)
                nd[ia], nd[ib] = nd[ib], nd[ia]
                cands.append((f"stk_swap_{ia}_{ib}", _join_top_fn(hdr, sig, nd, body, tail)))
        # Also try full reversal of stack-addressed decls
        if len(stk_decl_idxs) >= 3:
            nd = list(decls)
            rev = [decls[i] for i in reversed(stk_decl_idxs)]
            for pos, val in zip(stk_decl_idxs, rev):
                nd[pos] = val
            cands.append(("stk_rev", _join_top_fn(hdr, sig, nd, body, tail)))

    if frame_delta <= 0 or frame_delta > 512:
        return cands

    # 1) If an existing scalar `spXX` has `&spXX` taken, try resizing it to hold the missing struct/array bytes!
    for idx, d in enumerate(decls):
        m = re.match(r"^(\s*)(s32|u32|s16|u16|s8|u8|f32)\s+(sp[0-9A-Fa-f]+)\s*;\s*$", d)
        if m and f"&{m.group(3)}" in body_txt:
            ind, ty, nm = m.group(1), m.group(2), m.group(3)
            base_sz = _TYPE_SIZES.get(ty, 4)
            for total_sz in (base_sz + frame_delta, base_sz + frame_delta - 4, base_sz + frame_delta + 4):
                if total_sz >= 8:
                    nd = list(decls)
                    nd[idx] = f"{ind}s32 {nm}[{(total_sz + 3) // 4}];"
                    nb = [re.sub(rf"&\s*\b{re.escape(nm)}\b", nm, l) for l in body]
                    cands.append((f"resize_{nm}_{total_sz}", _join_top_fn(hdr, sig, nd, nb, tail)))

    # 2) Pure dead stack pad arrays (handles GCC 2.8.1's 8-byte alignment rounding cleanly)
    for pad_sz in sorted({frame_delta, max(1, frame_delta - 4), max(1, frame_delta - 8), frame_delta + 4}):
        if pad_sz <= 0:
            continue
        nd1 = [f"    u8 _stk_pad[{pad_sz}];"] + decls
        cands.append((f"pad_top_{pad_sz}", _join_top_fn(hdr, sig, nd1, body, tail)))
        nd2 = decls + [f"    u8 _stk_pad[{pad_sz}];"]
        cands.append((f"pad_bot_{pad_sz}", _join_top_fn(hdr, sig, nd2, body, tail)))
    return cands


# ---------------------------------------------------------------------------
# A3: Zero-peeking interprocedural ABI prototypes + own return type
# ---------------------------------------------------------------------------
def _split_call_args(arg_str: str) -> list:
    args, depth, cur = [], 0, []
    for ch in arg_str:
        if ch in "([{": depth += 1; cur.append(ch)
        elif ch in ")]}": depth -= 1; cur.append(ch)
        elif ch == "," and depth == 0: args.append("".join(cur).strip()); cur = []
        else: cur.append(ch)
    if cur: args.append("".join(cur).strip())
    return args


def _detect_retail_subword_ret_callees(words: list, vma: int, fn_vma_to_name: dict) -> dict:
    """Zero-peeking: detect callees whose return value in `$v0` is immediately sign-extended
    (`sll $v0, $v0, 16; sra r, $v0, 16` -> `s16`) or zero-extended (`andi r, $v0, 0xFFFF` -> `u16`)
    right after `jal target` in retail MIPS instructions! Prevents false `ext_s16` triggers."""
    out = {}
    n = len(words)
    for i, w in enumerate(words):
        if ((w >> 26) & 0x3F) == 0x03:  # jal
            tgt = (vma & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            cnm = fn_vma_to_name.get(tgt)
            if not cnm:
                continue
            # Inspect next 4 instructions after delay slot (`i+2 .. i+5`)
            for j in range(i + 2, min(n, i + 6)):
                w1 = words[j]
                op1, rs1, rt1, rd1, sa1, fn1 = (w1 >> 26) & 0x3F, (w1 >> 21) & 0x1F, (w1 >> 16) & 0x1F, (w1 >> 11) & 0x1F, (w1 >> 6) & 0x1F, w1 & 0x3F
                # `sll $v0, $v0, 16` (op=0, rt=2, rd=2, sa=16, fn=0) followed by `sra r, $v0, 16` (op=0, rt=2, sa=16, fn=3)
                if op1 == 0 and fn1 == 0 and rt1 == 2 and sa1 == 16 and j + 1 < n:
                    w2 = words[j + 1]
                    if ((w2 >> 26) & 0x3F) == 0 and (w2 & 0x3F) == 3 and ((w2 >> 16) & 0x1F) == rd1 and ((w2 >> 6) & 0x1F) == 16:
                        out.setdefault(cnm, set()).add("s16")
                # `andi r, $v0, 0xFFFF` (op=0x0C, rs=2, imm=0xFFFF)
                if op1 == 0x0C and rs1 == 2 and (w1 & 0xFFFF) == 0xFFFF:
                    out.setdefault(cnm, set()).add("u16")
    return out


def _gen_abi_candidates(src: str, abi_db: dict, fn_name: str, subword_rets: dict = None) -> list:
    parsed = _split_top_fn(src)
    if not parsed:
        return []
    hdr, sig, decls, body, tail = parsed
    body_txt = "\n".join(body)
    cands = []

    # 1) Rewrite extern callee prototypes using zero-peeking ABI DB
    def _build_hdr(use_alt_void: bool = False, include_params: bool = False):
        changed = False
        f32_callees = {}
        def _rep(m):
            nonlocal changed
            prefix, old_ret, star, nm, rest = m.groups()
            info = abi_db.get(nm)
            if not info:
                return m.group(0)
            # Never turn an extern into void if its return value is assigned/used in body!
            ret_used = bool(re.search(rf"(?:=|return|\(|,|\+|-|\*|&|\||!|<|>)\s*{re.escape(nm)}\s*\(", body_txt))
            new_ret = info["ret"]
            if use_alt_void and info.get("alt_ret"):
                new_ret = info["alt_ret"]
            if new_ret == "void" and ret_used:
                new_ret = old_ret.strip() + star.strip()
            if include_params and info["params"]:
                # Only add typed params when >=1 param inferred (never emit `(void)` which drops unused call-site args!)
                pstr = ", ".join(info["params"])
                if "f32" in info["params"]:
                    f32_callees[nm] = info["params"]
                new_line = f"{prefix}{new_ret} {nm}({pstr});"
            else:
                new_line = f"{prefix}{new_ret} {nm}{rest}"
            if new_line != m.group(0):
                changed = True
            return new_line

        nh = _EXT_FN_RE.sub(_rep, hdr)
        nb_txt = body_txt
        # Rewrite IEEE-754 hex float literals in f32 arg slots (RS-3)
        for nm, ptypes in f32_callees.items():
            f32_slots = {i for i, t in enumerate(ptypes) if t == "f32"}
            pat = re.compile(rf"\b{re.escape(nm)}\s*\(")
            pos, out_chunks = 0, []
            while True:
                mm = pat.search(nb_txt, pos)
                if not mm:
                    out_chunks.append(nb_txt[pos:])
                    break
                out_chunks.append(nb_txt[pos:mm.end()])
                i, depth = mm.end(), 1
                while i < len(nb_txt) and depth > 0:
                    if nb_txt[i] == "(": depth += 1
                    elif nb_txt[i] == ")": depth -= 1
                    i += 1
                raw = nb_txt[mm.end():i - 1]
                alist = _split_call_args(raw)
                if len(alist) == len(ptypes):
                    nal = []
                    for idx, a in enumerate(alist):
                        if idx in f32_slots and re.match(r"^(?:-?0x[0-9a-fA-F]+|0)$", a):
                            fl = _hex_to_f32_lit(int(a, 0) & 0xFFFFFFFF)
                            if fl:
                                a = fl
                                changed = True
                        nal.append(a)
                    out_chunks.append(", ".join(nal) + ")")
                else:
                    out_chunks.append(raw + ")")
                pos = i
            nb_txt = "".join(out_chunks)
        return (nh, nb_txt.splitlines()) if changed else None

    for tag, alt, inc_p in (
        ("abi_ret_only", False, False),
        ("abi_ret_and_params", False, True),
        ("abi_alt_ret", True, False),
    ):
        res = _build_hdr(alt, inc_p)
        if res:
            cands.append((tag, _join_top_fn(res[0], sig, decls, res[1], tail)))

    # 2) Individual callee return-type flips (void <-> s32, AND s32 -> s16/u16 when return value is used!)
    for m in list(_EXT_FN_RE.finditer(hdr))[:10]:
        old_ret, star, nm = m.group(2).strip(), m.group(3).strip(), m.group(4)
        if not re.search(rf"\b{re.escape(nm)}\s*\(", body_txt):
            continue
        ret_used = bool(re.search(rf"(?:=|return|\(|,|\+|-|\*|&|\||!|<|>)\s*{re.escape(nm)}\s*\(", body_txt))
        if old_ret != "void" and not ret_used:
            nh = hdr[:m.start()] + f"{m.group(1)}void {nm}{m.group(5)}" + hdr[m.end():]
            cands.append((f"ext_void_{nm}", _join_top_fn(nh, sig, decls, body, tail)))
        elif old_ret == "void":
            nh = hdr[:m.start()] + f"{m.group(1)}s32 {nm}{m.group(5)}" + hdr[m.end():]
            cands.append((f"ext_s32_{nm}", _join_top_fn(nh, sig, decls, body, tail)))
        elif ret_used and old_ret in ("s32", "u32") and not star and subword_rets and nm in subword_rets:
            # Retail-verified subword return type (`sll $v0, 16; sra` -> `s16`, `andi 0xFFFF` -> `u16`, fixes func_80036a30!)
            for sub_r in sorted(subword_rets[nm]):
                nh = hdr[:m.start()] + f"{m.group(1)}{sub_r} {nm}{m.group(5)}" + hdr[m.end():]
                cands.append((f"ext_{sub_r}_{nm}", _join_top_fn(nh, sig, decls, body, tail)))

    # 3) Own function return type fix (s32 -> void when ABI says void or m2c emitted dummy `return var_v0;`)
    own = abi_db.get(fn_name)
    if sig.lstrip().startswith("s32 ") and (not own or own["ret"] == "void" or own.get("alt_ret") == "void" or "return var_v0;" in body_txt):
        # Convert `return var_v0;` -> `return;` (and drop trailing `return;`)
        nb = [re.sub(r"^(\s*)return\s+var_v0\s*;\s*$", r"\1return;", l) for l in body]
        if nb and nb[-1].strip() == "return;":
            nb = nb[:-1]
        if not re.search(r"\breturn\s+[^;]+;", "\n".join(nb)):
            nsig = re.sub(r"^(\s*)s32\b", r"\1void", sig, count=1)
            cands.append(("own_ret_void", _join_top_fn(hdr, nsig, decls, nb, tail)))
    elif sig.lstrip().startswith("void ") and own and own["ret"] == "s32":
        nsig = re.sub(r"^(\s*)void\b", r"\1s32", sig, count=1)
        cands.append(("own_ret_s32", _join_top_fn(hdr, nsig, decls, body, tail)))

    # 4) Pass-through argument recovery (BOTH leading `callee(x)` -> `callee(arg0, arg1, arg2, x)`
    #    AND middle `callee(arg0, x)` -> `callee(arg0, arg1, arg2, x)`, fixes ovl22_80165178!)
    pt_body = body_txt
    pt_sig = sig
    pt_changed = False
    max_needed_arg = -1
    for m_ext in _EXT_FN_RE.finditer(hdr):
        cnm = m_ext.group(4)
        cinfo = abi_db.get(cnm)
        if not cinfo or not cinfo.get("params"):
            continue
        expected_n = len(cinfo["params"])
        if expected_n < 2 or expected_n > 6:
            continue
        pat_call = re.compile(rf"\b{re.escape(cnm)}\s*\(")
        pos, chunks = 0, []
        local_chg = False
        while True:
            mc = pat_call.search(pt_body, pos)
            if not mc:
                chunks.append(pt_body[pos:])
                break
            chunks.append(pt_body[pos : mc.end()])
            i, depth = mc.end(), 1
            while i < len(pt_body) and depth > 0:
                if pt_body[i] == "(": depth += 1
                elif pt_body[i] == ")": depth -= 1
                i += 1
            raw_a = pt_body[mc.end() : i - 1].strip()
            alist = _split_call_args(raw_a) if raw_a else []
            missing = expected_n - len(alist)
            if 1 <= missing <= 3:
                # Case A: arg0 not in call -> prepend arg0..arg{missing-1}
                prepend = [f"arg{k}" for k in range(missing)]
                if all(p not in raw_a for p in prepend):
                    chunks.append(", ".join(prepend + alist) + ")")
                    max_needed_arg = max(max_needed_arg, missing - 1)
                    local_chg = True
                # Case B: arg0 IS first arg, missing middle args arg1..arg{missing} (e.g. func(arg0, 0) -> func(arg0, arg1, arg2, 0))
                elif alist and alist[0] == "arg0":
                    mid_ins = [f"arg{k}" for k in range(1, missing + 1)]
                    if all(p not in raw_a for p in mid_ins):
                        chunks.append(", ".join([alist[0]] + mid_ins + alist[1:]) + ")")
                        max_needed_arg = max(max_needed_arg, missing)
                        local_chg = True
                    else:
                        chunks.append(raw_a + ")")
                else:
                    chunks.append(raw_a + ")")
            else:
                chunks.append(raw_a + ")")
            pos = i
        if local_chg:
            pt_body = "".join(chunks)
            pt_changed = True
    if pt_changed:
        pm_s = re.search(r"\(([^)]*)\)", pt_sig)
        if pm_s:
            cur_p = pm_s.group(1).strip()
            plist = [] if (not cur_p or cur_p == "void") else [p.strip() for p in cur_p.split(",") if p.strip()]
            for k in range(len(plist), max_needed_arg + 1):
                plist.append(f"s32 arg{k}")
            pt_sig = pt_sig[: pm_s.start(1)] + ", ".join(plist) + pt_sig[pm_s.end(1) :]
        cands.append(("passthrough_args", _join_top_fn(hdr, pt_sig, decls, pt_body.splitlines(), tail)))

    # 5) Indirect function-pointer table pass-through (fixes ovl25_80162138, func_8007c084!)
    # `((s32 (*)()) expr)()` -> `((s32 (*)(void *)) expr)(arg0)` or `(arg0, arg1, arg2)`
    if "(*)())" in body_txt and "arg0" in sig:
        for tag, ptypes, pargs in (
            ("fnptr_arg0", "void *", "arg0"),
            ("fnptr_arg012", "void *, s32, s32", "arg0, arg1, arg2"),
        ):
            if "arg1" in pargs and "arg1" not in sig:
                continue
            nb_fn = re.sub(
                r"\(\(\s*(s32|void)\s*\(\*\)\(\s*\)\s*\)\s*([^;\n]+?)\)\s*\(\s*\)",
                rf"((\1 (*)({ptypes})) \2)({pargs})",
                body_txt,
            )
            if nb_fn != body_txt:
                cands.append((tag, _join_top_fn(hdr, sig, decls, nb_fn.splitlines(), tail)))

    return cands


# ---------------------------------------------------------------------------
# A4: Stack-struct & global aggregate-copy coalescing (&sp10, sp12, sp14)
# ---------------------------------------------------------------------------
def _gen_stack_struct_candidates(src: str, frame_delta: int = 0) -> list:
    parsed = _split_top_fn(src)
    if not parsed:
        return []
    hdr, sig, decls, body, tail = parsed
    body_txt = "\n".join(body)

    # Parse all `spXX` stack variable declarations
    sp_vars = []  # (decl_idx, off_int, type_str, name, arr_len)
    for idx, d in enumerate(decls):
        m = re.match(r"^\s*(s8|u8|s16|u16|s32|u32|f32|f64|void\s*\*)\s+(sp([0-9A-Fa-f]+))(?:\[(\d+)\])?\s*;\s*$", d)
        if m:
            ty = m.group(1).strip()
            nm = m.group(2)
            off = int(m.group(3), 16)
            alen = int(m.group(4)) if m.group(4) else 0
            sz = _TYPE_SIZES.get(ty, 4) * (alen if alen else 1)
            sp_vars.append((idx, off, sz, ty, nm, alen))

    if len(sp_vars) < 2:
        return []

    sp_vars.sort(key=lambda x: x[1])
    # Cluster contiguous/near-contiguous spXX variables (gap <= 24 bytes for MATRIX/SVECTOR) where at least one escapes via `&spXX`
    clusters = []
    cur = [sp_vars[0]]
    for sv in sp_vars[1:]:
        prev_end = cur[-1][1] + cur[-1][2]
        if sv[1] - prev_end <= 24:
            cur.append(sv)
        else:
            if len(cur) >= 2:
                clusters.append(cur)
            cur = [sv]
    if len(cur) >= 2:
        clusters.append(cur)

    cands = []
    # Also try splitting pairs of spaced `spXX` scalars into equal-sized arrays (e.g. `s16 sp10; s16 sp18;` -> `s16 sp10[4]; s16 sp18[4];`, fixes ovl02_8017da9c!)
    if len(sp_vars) == 2 and sp_vars[0][3] == sp_vars[1][3] and sp_vars[0][5] == 0 and sp_vars[1][5] == 0:
        gap = sp_vars[1][1] - sp_vars[0][1]
        tsz = _TYPE_SIZES.get(sp_vars[0][3], 4)
        if gap > tsz and gap % tsz == 0 and 2 <= gap // tsz <= 16:
            alen = gap // tsz
            nd = list(decls)
            for idx_d, _, _, ty_d, nm_d, _ in sp_vars:
                ind_d = nd[idx_d][: len(nd[idx_d]) - len(nd[idx_d].lstrip())]
                nd[idx_d] = f"{ind_d}{ty_d} {nm_d}[{alen}];"
            nb_arr = body_txt
            for _, _, _, _, nm_d, _ in sp_vars:
                nb_arr = re.sub(rf"&\s*\b{re.escape(nm_d)}\b", nm_d, nb_arr)
                nb_arr = re.sub(rf"(?<!\[)\b{re.escape(nm_d)}\b(?!\[)", f"{nm_d}[0]", nb_arr)
            cands.append((f"split_sp_arr_{alen}", _join_top_fn(hdr, sig, nd, nb_arr.splitlines(), tail)))
    for cl in clusters:
        base_off = cl[0][1]
        base_nm = cl[0][4]
        if not any(f"&{sv[4]}" in body_txt for sv in cl):
            continue

        # Check Case B: contiguous global aggregate initializer (e.g. func_8007d9e0: sp10[0] = *(s32 *)&D_...; sp14 = *(s16 *)((s8 *)&D_... + 4);)
        init_glob = None
        g_m = re.search(rf"\b{re.escape(base_nm)}(?:\[0\])?\s*=\s*\(?.*?\*?\(\s*(?:s32|u32|s16|u16)\s*\*\s*\)\s*\(?&([A-Za-z_]\w*)\)?", body_txt)
        if g_m:
            init_glob = g_m.group(1)

        # Build struct definition for Case A (coalesced stack struct)
        st_name = f"_StkStruct_{base_off:x}"
        var_name = f"_stk_{base_off:x}"
        fields = []
        cursor = base_off
        fmap = {}  # old_name -> field_name
        for _, off, sz, ty, nm, alen in cl:
            if off > cursor:
                fields.append(f"    u8 _pad_{cursor - base_off:x}[{off - cursor}];")
                cursor = off
            fnm = f"f{off - base_off:x}"
            if alen:
                fields.append(f"    {ty} {fnm}[{alen}];")
            else:
                fields.append(f"    {ty} {fnm};")
            fmap[nm] = fnm
            cursor = off + sz

        # Try exact size AND tail-padded to 4/8-byte alignment (e.g. SVECTOR = 8 bytes: vx,vy,vz,pad)
        span = cursor - base_off
        pad_variants = [0]
        if span % 4 != 0:
            pad_variants.append(4 - (span % 4))
        if span % 8 != 0:
            pad_variants.append(8 - (span % 8))
        if frame_delta > 0 and frame_delta <= 64:
            pad_variants.append(frame_delta)

        drop_idxs = {sv[0] for sv in cl}
        for extra_pad in sorted(set(pad_variants)):
            flds = list(fields)
            if extra_pad > 0:
                flds.append(f"    u8 _tail_pad[{extra_pad}];")
            st_def = f"typedef struct {{\n" + "\n".join(flds) + f"\n}} {st_name};"
            nh = hdr + ("\n\n" if hdr else "") + st_def
            nd = [f"    {st_name} {var_name};"] + [d for i, d in enumerate(decls) if i not in drop_idxs]
            nb_txt = body_txt
            # Replace &base_nm -> &var_name first, then member refs
            nb_txt = re.sub(rf"&\s*\b{re.escape(base_nm)}\b(?!\[)", f"&{var_name}", nb_txt)
            for old_nm, fnm in fmap.items():
                nb_txt = re.sub(rf"\b{re.escape(old_nm)}\b", f"{var_name}.{fnm}", nb_txt)
            cands.append((f"stk_struct_{base_off:x}_p{extra_pad}", _join_top_fn(nh, sig, nd, nb_txt.splitlines(), tail)))

        # Case B: if initialized from a global D_XXXXXXXX (like `S7d9e0Tbl tbl = D_800b9c18;`)
        if init_glob and cl[0][3] in ("s16", "u16", "s32", "u32", "s8", "u8"):
            elem_t = cl[0][3]
            elem_sz = _TYPE_SIZES[elem_t]
            if span % elem_sz == 0 and 2 <= span // elem_sz <= 32:
                cnt = span // elem_sz
                t_name = f"_AggTbl_{base_off:x}"
                v_name = f"_tbl_{base_off:x}"
                st_def = f"typedef struct {{ {elem_t} a[{cnt}]; }} {t_name};"
                nh = re.sub(
                    rf"^extern\s+[^;\n]+\b{re.escape(init_glob)}\b\s*;",
                    f"{st_def}\nextern {t_name} {init_glob};",
                    hdr,
                    flags=re.M,
                )
                if nh != hdr:
                    nd = [f"    {t_name} {v_name};"] + [d for i, d in enumerate(decls) if i not in drop_idxs]
                    nb_lines = []
                    inserted_init = False
                    cl_nms = {sv[4] for sv in cl}
                    for ln in body:
                        # Drop the split copy lines from init_glob into spXX
                        if init_glob in ln and any(re.search(rf"\b{re.escape(nm)}\b", ln) for nm in cl_nms):
                            if not inserted_init:
                                ind = ln[: len(ln) - len(ln.lstrip())]
                                nb_lines.append(f"{ind}{v_name} = {init_glob};")
                                inserted_init = True
                            continue
                        nln = ln
                        nln = re.sub(rf"\(&{re.escape(base_nm)}\[0\]\)", f"{v_name}.a", nln)
                        nln = re.sub(rf"&\s*{re.escape(base_nm)}\b", f"{v_name}.a", nln)
                        nb_lines.append(nln)
                    if inserted_init:
                        cands.append((f"agg_copy_{init_glob}", _join_top_fn(nh, sig, nd, nb_lines, tail)))
    return cands


# ---------------------------------------------------------------------------
# A5: Overflowing-store & exact load/store width/signedness fixing
# ---------------------------------------------------------------------------
def _fix_overflowing_stores(src: str) -> str:
    """Fix impossible m2c store casts like `(*(u8 *)((s8 *)(arg0) + (6))) = 0x100;` -> `s16 *`."""
    def _rep(m):
        prefix, ty, mid, val_s = m.groups()
        val = int(val_s, 0)
        if ty in ("u8", "s8") and (val > 0xFF or val < -128):
            new_ty = "u16" if val > 0x7FFF else "s16"
            if val > 0xFFFF or val < -32768:
                new_ty = "s32"
            return f"{prefix}{new_ty}{mid}{val_s}"
        if ty in ("u16", "s16") and (val > 0xFFFF or val < -32768):
            return f"{prefix}s32{mid}{val_s}"
        return m.group(0)

    pat = re.compile(r"(\(\*\()(u8|s8|u16|s16)( \*\)[^;\n=]+?\)\s*=\s*)(-?0x[0-9a-fA-F]+|-?\d+)\b")
    return pat.sub(_rep, src)


def _gen_sign_width_candidates(src: str, diff_info: dict) -> list:
    cands = []
    # First always try deterministic overflow fix
    ov = _fix_overflowing_stores(src)
    if ov != src:
        cands.append(("fix_overflow_store", ov))

    # Targeted flips guided by diff_info["sign_diffs"]
    sign_diffs = diff_info.get("sign_diffs", [])
    want_flips = set()
    for _, mc, mr in sign_diffs:
        if {mc, mr} == {"lb", "lbu"}: want_flips.add(("s8", "u8"))
        elif {mc, mr} == {"lh", "lhu"}: want_flips.add(("s16", "u16"))
        elif {mc, mr} == {"sb", "sh"}: want_flips.add(("u8", "u16")); want_flips.add(("s8", "s16"))
        elif {mc, mr} in ({"slt", "sltu"}, {"slti", "sltiu"}, {"srl", "sra"}, {"div", "divu"}):
            want_flips.add(("s32", "u32"))

    # Even if sign_diffs is empty (e.g. length shifted), try global s8<->u8 / s16<->u16 on casts
    def _safe_cast_sub(code: str, x: str, y: str, single_idx: int = None) -> str:
        """Flip `(*(x *)...)` -> `(*(y *)...)`, NEVER widening byte deref to 16-bit at an odd offset!"""
        widening_to_16 = x in ("u8", "s8") and y in ("u16", "s16")
        out_parts, pos, hit = [], 0, 0
        for m in re.finditer(rf"\(\*\({x} \*\)", code):
            if widening_to_16:
                # Check if followed by `+ (0xODD)` or `+ ODD`
                after = code[m.end() : m.end() + 80]
                om = re.search(r"\+\s*\(?(0x[0-9a-fA-F]+|\d+)\)?", after)
                if om and (int(om.group(1), 0) % 2 != 0):
                    continue
            if single_idx is None or hit == single_idx:
                out_parts.append(code[pos : m.start()])
                out_parts.append(f"(*({y} *)")
                pos = m.end()
            hit += 1
            if single_idx is not None and hit > single_idx:
                break
        out_parts.append(code[pos:])
        return "".join(out_parts)

    for a, b in (list(want_flips) or [("s8", "u8"), ("s16", "u16")]):
        for x, y in ((a, b), (b, a)):
            if f"(*({x} *)" in src:
                v_all = _safe_cast_sub(src, x, y, single_idx=None)
                if v_all != src:
                    cands.append((f"all_cast_{x}_{y}", v_all))
                # Individual occurrences (first 10)
                for k in range(10):
                    vk = _safe_cast_sub(src, x, y, single_idx=k)
                    if vk == src:
                        break
                    cands.append((f"cast_{k}_{x}_{y}", vk))

    # Flip negative byte/short literals on stores (`= -0x80;` -> `= 0x80U;`)
    for k, m in enumerate(list(re.finditer(r"=\s*(-0x[0-9a-fA-F]+|-\d+)\s*;", src))[:6]):
        val = int(m.group(1), 0)
        if -128 <= val < 0:
            v = src[:m.start(1)] + f"0x{val & 0xFF:x}U" + src[m.end(1):]
            cands.append((f"neg_u8_{k}", v))
        elif -32768 <= val < 0:
            v = src[:m.start(1)] + f"0x{val & 0xFFFF:x}U" + src[m.end(1):]
            cands.append((f"neg_u16_{k}", v))
    return cands


def _fold_split_global_bases(src: str) -> str:
    """Fold m2c split-address global pointers like:
      `var_v1 = &D_800c76b0 + 0x6000; ... (*(T *)((s8 *)(var_v1) + (0x1A7A)))`
    back into unified `(*(T *)((s8 *)(&D_800c76b0) + (0x19A7A)))` BEFORE struct synthesis!
    (Because `extern s32 D_...;` scales `+ 0x6000` by `sizeof(s32)=4` -> `+0x18000` bytes!)
    """
    parsed = _split_top_fn(src)
    if not parsed:
        return src
    hdr, sig, decls, body, tail = parsed
    body_txt = "\n".join(body)
    m_all = list(re.finditer(
        r"^[ \t]*([A-Za-z_]\w*)\s*=\s*(?:\([^;\n]*\)\s*\(\s*\((?:unsigned char|u8|s8)\s*\*\)\s*)?&((?:ovl\d+_)?D_[0-9a-f]{8})\s*\+\s*(0x[0-9a-fA-F]+|\d+)\s*\)?\s*;\s*$",
        body_txt,
        re.M,
    ))
    if not m_all:
        return src
    # Group by (var_name) — only fold if every assignment to var_name uses the exact same (gsym, byte_delta)!
    by_var = defaultdict(set)
    for m in m_all:
        is_byte_cast = ("unsigned char" in m.group(0) or "u8 *" in m.group(0) or "s8 *" in m.group(0))
        by_var[m.group(1)].add((m.group(2), int(m.group(3), 0), is_byte_cast))
    nb_txt = body_txt
    changed = False
    for vnm, targets in by_var.items():
        if len(targets) != 1:
            continue
        # Ensure vnm is not assigned anything else in body
        all_assigns = re.findall(rf"(?<![.\->])\b{re.escape(vnm)}\s*=(?!=)", nb_txt)
        if len(all_assigns) != sum(1 for m in m_all if m.group(1) == vnm):
            continue
        gsym, elem_delta, is_byte_cast = next(iter(targets))
        if is_byte_cast:
            byte_delta = elem_delta
        else:
            gm = re.search(rf"^extern\s+(u8|s8|u16|s16|u32|s32|f32)\s+{re.escape(gsym)}\b", hdr, re.M)
            esz = _TYPE_SIZES.get(gm.group(1), 4) if gm else 4
            byte_delta = elem_delta * esz
        if byte_delta <= 0 or byte_delta > 0x30000:
            continue
        # Replace derefs `(*(T *)((s8 *)(vnm) + (OFF)))` -> `(*(T *)((s8 *)(&gsym) + (byte_delta + OFF)))`
        def _rep_split(mm):
            ty, off_s = mm.group(1), mm.group(2)
            tot = byte_delta + int(off_s, 0)
            return f"(*({ty} *)((s8 *)(&{gsym}) + (0x{tot:X})))"
        nb2 = re.sub(
            rf"\(\*\((u8|s8|u16|s16|u32|s32|f32|f64|void\s*\*|s32\s*\*|u32\s*\*)\s*\*\)\s*\(\((?:s8|u8|unsigned char)\s*\*\)\s*\({re.escape(vnm)}\)\s*\+\s*\(?(0x[0-9a-fA-F]+|\d+)\)?\)\)",
            _rep_split,
            nb_txt,
        )
        if nb2 != nb_txt:
            # Drop the now-dead `vnm = ... &gsym + elem_delta;` lines if vnm has no remaining uses
            nb3 = re.sub(
                rf"^[ \t]*{re.escape(vnm)}\s*=\s*(?:\([^;\n]*\)\s*\(\s*\((?:unsigned char|u8|s8)\s*\*\)\s*)?&{re.escape(gsym)}\s*\+\s*(?:0x[0-9a-fA-F]+|\d+)\s*\)?\s*;\n?",
                "",
                nb2,
                flags=re.M,
            )
            if not re.search(rf"\b{re.escape(vnm)}\b", nb3):
                nb_txt = nb3
                changed = True
    return _join_top_fn(hdr, sig, decls, nb_txt.splitlines(), tail) if changed else src


def _gen_coupled_loop_ptr_candidates(src: str) -> list:
    """A6c: Un-split GCC loop.c coupled shadow pointers emitted by m2c!
    Example (func_80052e58):
      `var_a1 = var_a0 + 1; do { ... (*(u16 *)((s8 *)(var_a1) + (1))) ... var_a0 += 0xA; var_a1 += 0xA; }`
    Folds `var_a1` back into `var_a0` (adjusting offsets by +K so 1,3,5,7 -> 2,4,6,8!) and optionally
    synthesizes a stride-S struct on `var_a0` so GCC's own loop.c re-emits the exact retail GIV!
    """
    parsed = _split_top_fn(src)
    if not parsed:
        return []
    hdr, sig, decls, body, tail = parsed
    body_txt = "\n".join(body)
    cands = []

    # Pattern 1: `ptrB = ptrA + K;` where ptrA & ptrB both increment by same stride S in loop
    for m_rel in re.finditer(r"^[ \t]*([A-Za-z_]\w*)\s*=\s*([A-Za-z_]\w*)\s*\+\s*(0x[0-9a-fA-F]+|\d+)\s*;\s*$", body_txt, re.M):
        ptr_b, ptr_a, k_s = m_rel.groups()
        if ptr_a == ptr_b:
            continue
        k_val = int(k_s, 0)
        if not (1 <= k_val <= 0x100):
            continue
        # Verify both advance by the same stride S (`ptr_a += S;` and `ptr_b += S;`)
        ma_inc = re.search(rf"^[ \t]*{re.escape(ptr_a)}\s*\+=\s*(0x[0-9a-fA-F]+|\d+)\s*;\s*$", body_txt, re.M)
        mb_inc = re.search(rf"^[ \t]*{re.escape(ptr_b)}\s*\+=\s*(0x[0-9a-fA-F]+|\d+)\s*;\s*$", body_txt, re.M)
        if not (ma_inc and mb_inc) or int(ma_inc.group(1), 0) != int(mb_inc.group(1), 0):
            continue
        stride = int(ma_inc.group(1), 0)
        if not (2 <= stride <= 0x200):
            continue

        # Rewrite all derefs of ptr_b into ptr_a + (k_val + off)
        nb_txt = body_txt
        def _rep_b_off(mm):
            ty, off_s = mm.group(1), mm.group(2)
            return f"(*({ty} *)((s8 *)({ptr_a}) + (0x{k_val + int(off_s, 0):X})))"
        nb_txt = re.sub(
            rf"\(\*\((u8|s8|u16|s16|u32|s32|f32|void\s*\*|s32\s*\*|u32\s*\*)\s*\*\)\s*\(\((?:s8|u8|unsigned char)\s*\*\)\s*\({re.escape(ptr_b)}\)\s*\+\s*\(?(0x[0-9a-fA-F]+|\d+)\)?\)\)",
            _rep_b_off,
            nb_txt,
        )
        nb_txt = re.sub(
            rf"\(\*\((u8|s8|u16|s16|u32|s32|f32|void\s*\*|s32\s*\*|u32\s*\*)\s*\*\)\s*\({re.escape(ptr_b)}\)\)",
            rf"(*(\1 *)((s8 *)({ptr_a}) + (0x{k_val:X})))",
            nb_txt,
        )
        nb_txt = re.sub(rf"\*{re.escape(ptr_b)}\b", f"(*(u8 *)((s8 *)({ptr_a}) + (0x{k_val:X})))", nb_txt)
        # Drop `ptr_b = ptr_a + K;` and `ptr_b += S;`
        nb_txt = re.sub(rf"^[ \t]*{re.escape(ptr_b)}\s*=\s*{re.escape(ptr_a)}\s*\+\s*(?:0x[0-9a-fA-F]+|\d+)\s*;\n?", "", nb_txt, flags=re.M)
        nb_txt = re.sub(rf"^[ \t]*{re.escape(ptr_b)}\s*\+=\s*(?:0x[0-9a-fA-F]+|\d+)\s*;\n?", "", nb_txt, flags=re.M)
        if not re.search(rf"\b{re.escape(ptr_b)}\b", nb_txt):
            # Candidate 1: raw folded pointer
            folded_src = _join_top_fn(hdr, sig, decls, nb_txt.splitlines(), tail)
            cands.append((f"unsplit_giv_{ptr_b}", folded_src))
            # Candidate 2: synthesize stride-S typedef struct for `ptr_a` (`ptr_a += 1;` -> `ptr_a++`!)
            off_map = defaultdict(set)
            if re.search(rf"\*{re.escape(ptr_a)}\b", nb_txt):
                off_map[0].add("u8")
            for md in re.finditer(rf"\(\*\((u8|s8|u16|s16|u32|s32|f32)\s*\*\)\s*\(\((?:s8|u8|unsigned char)\s*\*\)\s*\({re.escape(ptr_a)}\)\s*\+\s*\(?(0x[0-9a-fA-F]+|\d+)\)?\)\)", nb_txt):
                off_map[int(md.group(2), 0)].add(md.group(1))
            if len(off_map) >= 2 and max(off_map) < stride:
                st_nm = f"_GivS_{ptr_a}"
                flds, cur_o, fmap = [], 0, {}
                ok_s = True
                for o in sorted(off_map):
                    tys = [t for t in sorted(off_map[o]) if o % _TYPE_ALIGN.get(t, 4) == 0]
                    if not tys or o < cur_o:
                        ok_s = False
                        break
                    if o > cur_o:
                        flds.append(f"    u8 _p_{cur_o:x}[{o - cur_o}];")
                        cur_o = o
                    ty = tys[0]
                    flds.append(f"    {ty} f{o:x};")
                    fmap[(o, ty)] = f"f{o:x}"
                    cur_o = o + _TYPE_SIZES.get(ty, 4)
                if ok_s and cur_o <= stride:
                    if cur_o < stride:
                        flds.append(f"    u8 _tail[{stride - cur_o}];")
                    st_def = f"typedef struct {{\n" + "\n".join(flds) + f"\n}} {st_nm};"
                    nh_s = hdr + "\n\n" + st_def
                    nd_s = [re.sub(rf"^(\s*)(?:u8|s8|void)\s*\*\s*{re.escape(ptr_a)}\s*;", rf"\1{st_nm} *{ptr_a};", d) for d in decls]
                    nb_s = nb_txt
                    nb_s = re.sub(rf"(\b{re.escape(ptr_a)}\s*=\s*)([A-Za-z_]\w*)\s*;", rf"\1({st_nm} *)\2;", nb_s)
                    if (0, "u8") in fmap:
                        nb_s = re.sub(rf"\*{re.escape(ptr_a)}\b", f"{ptr_a}->{fmap[(0, 'u8')]}", nb_s)
                    for (o, ty), fnm in fmap.items():
                        nb_s = re.sub(
                            rf"\(\*\({ty} \*\)\(\(s8 \*\)\({re.escape(ptr_a)}\) \+ \(0x{o:X}\)\)\)",
                            f"{ptr_a}->{fnm}",
                            nb_s,
                        )
                    nb_s = re.sub(rf"\b{re.escape(ptr_a)}\s*\+=\s*(?:0x[0-9a-fA-F]+|\d+)\s*;", f"{ptr_a}++;", nb_s)
                    cands.append((f"unsplit_giv_struct_{ptr_a}", _join_top_fn(nh_s, sig, nd_s, nb_s.splitlines(), tail)))
    return cands


# ---------------------------------------------------------------------------
# A6: Automatic typedef struct synthesis for base pointers & global structs
# ---------------------------------------------------------------------------
def _synthesize_structs(src: str) -> list:
    """Convert raw `(*(T *)((s8 *)(base) + (0xOFF)))` accesses into clean `typedef struct`
    for pointer params (`arg0..arg3`) and global structs (like `D_800c76b0`), giving GCC
    authentic MEM_IN_STRUCT_P / TBAA alias sets.
    """
    parsed = _split_top_fn(src)
    if not parsed:
        return []
    hdr, sig, decls, body, tail = parsed
    body_txt = "\n".join(body)

    # Pattern for m2c raw offset deref: (*(TYPE *)((s8 *)(BASE) + (OFF))) or (*(TYPE *)(BASE))
    deref_off_re = re.compile(
        r"\(\*\((u8|s8|u16|s16|u32|s32|f32|f64|void\s*\*|s32\s*\*|u32\s*\*)\s*\*\)\s*\(\((?:s8|u8|unsigned char)\s*\*\)\s*\((&?[A-Za-z_]\w*)\)\s*\+\s*\(?(0x[0-9a-fA-F]+|\d+)\)?\)\)"
    )
    deref_zero_re = re.compile(
        r"\(\*\((u8|s8|u16|s16|u32|s32|f32|f64|void\s*\*|s32\s*\*|u32\s*\*)\s*\*\)\s*\((&?[A-Za-z_]\w*)\)\)"
    )

    accesses = defaultdict(lambda: defaultdict(set))  # base -> off -> set(types)
    for m in deref_off_re.finditer(body_txt):
        ty, base, off_s = re.sub(r"\s+", " ", m.group(1).strip()), m.group(2), m.group(3)
        accesses[base][int(off_s, 0)].add(ty)
    for m in deref_zero_re.finditer(body_txt):
        ty, base = re.sub(r"\s+", " ", m.group(1).strip()), m.group(2)
        if base in accesses:
            accesses[base][0].add(ty)

    # Identify eligible bases: function parameter (`arg0..arg3`), global address (`&D_...`), OR global pointer (`D_...` / `ovlXX_D_...`)!
    pm = re.search(r"\(([^)]*)\)", sig)
    param_names = set()
    if pm:
        for part in pm.group(1).split(","):
            toks = re.findall(r"[A-Za-z_]\w*", part)
            if toks:
                param_names.add(toks[-1])
    ext_globals = set(re.findall(r"^extern\s+[^;\n(]+\b([A-Za-z_]\w*)\s*;\s*$", hdr, re.M))

    struct_defs = []
    nh = hdr
    nsig = sig
    nb_txt = body_txt
    rewritten_any = False

    for base, off_map in list(accesses.items()):
        if len(off_map) < 2:
            continue
        is_glob_addr = base.startswith("&D_") or base.startswith("&ovl")
        is_glob_ptr = (not is_glob_addr) and (base in ext_globals)
        if not is_glob_addr and not is_glob_ptr and base not in param_names:
            continue

        # Check alignment/overlap: sort offsets and build fields (use union on same-offset multi-type)
        sorted_offs = sorted(off_map.keys())
        # Bail if negative or huge (> 0x40000)
        if sorted_offs[0] < 0 or sorted_offs[-1] > 0x40000:
            continue

        st_nm = f"_AutoS_{base.lstrip('&')}"
        fields = []
        field_access = {}  # (off, ty) -> member_expr
        cursor = 0
        ok = True
        for off in sorted_offs:
            if off < cursor:
                continue
            # Filter out misaligned types at this offset (e.g. bogus u16 at odd offset) instead of aborting entire struct!
            tys = [ty for ty in sorted(off_map[off]) if off % _TYPE_ALIGN.get(ty, 4) == 0]
            if not tys:
                continue
            if off > cursor:
                fields.append(f"    u8 _p_{cursor:x}[{off - cursor}];")
                cursor = off
            if len(tys) == 1:
                ty = tys[0]
                sz = _TYPE_SIZES.get(ty, 4)
                fnm = f"f{off:x}"
                fields.append(f"    {ty} {fnm};")
                field_access[(off, ty)] = fnm
                cursor = off + sz
            else:
                # Overlapping types at exact same offset -> union!
                un_nm = f"u{off:x}"
                uflds = []
                max_sz = 1
                for ui, ty in enumerate(tys):
                    sz = _TYPE_SIZES.get(ty, 4)
                    max_sz = max(max_sz, sz)
                    uf = f"v{ui}"
                    uflds.append(f"{ty} {uf};")
                    field_access[(off, ty)] = f"{un_nm}.{uf}"
                fields.append(f"    union {{ {' '.join(uflds)} }} {un_nm};")
                cursor = off + max_sz

        if not ok or len(field_access) < 2:
            continue

        struct_defs.append(f"typedef struct {{\n" + "\n".join(fields) + f"\n}} {st_nm};")
        if is_glob_addr:
            gnm = base[1:]
            nh2 = re.sub(rf"^extern\s+[^;\n]+\b{re.escape(gnm)}\b\s*;", f"extern {st_nm} {gnm};", nh, flags=re.M)
            if nh2 == nh:
                continue
            nh = nh2
            acc_prefix = f"{gnm}."
        elif is_glob_ptr:
            nh2 = re.sub(rf"^extern\s+[^;\n]+\b{re.escape(base)}\b\s*;", f"extern {st_nm} *{base};", nh, flags=re.M)
            if nh2 == nh:
                continue
            nh = nh2
            acc_prefix = f"{base}->"
        else:
            nsig2 = re.sub(rf"\b(?:void\s*\*|s32|u32|[A-Za-z_]\w*\s*\*)\s*\b{re.escape(base)}\b", f"{st_nm} *{base}", nsig, count=1)
            if nsig2 == nsig:
                continue
            nsig = nsig2
            acc_prefix = f"{base}->"

        # Replace raw derefs with struct field accesses
        def _rep_off(m):
            ty = re.sub(r"\s+", " ", m.group(1).strip())
            b = m.group(2)
            o = int(m.group(3), 0)
            if b == base and (o, ty) in field_access:
                return f"{acc_prefix}{field_access[(o, ty)]}"
            return m.group(0)

        def _rep_zero(m):
            ty = re.sub(r"\s+", " ", m.group(1).strip())
            b = m.group(2)
            if b == base and (0, ty) in field_access:
                return f"{acc_prefix}{field_access[(0, ty)]}"
            return m.group(0)

        nb_txt = deref_off_re.sub(_rep_off, nb_txt)
        nb_txt = deref_zero_re.sub(_rep_zero, nb_txt)
        # Critical pointer-scaling guard: if `base` is now a struct pointer (`_AutoS_* *`),
        # convert any remaining bare byte-offset arithmetic `base + off` -> `((u8 *)base) + off`
        # so C never scales `off` by `sizeof(_AutoS_*)` (fixes func_8003efbc 52->3016 bug!).
        if not is_glob_addr:
            def _guard_ptr_arith(m):
                pre = nb_txt[max(0, m.start() - 18) : m.start()]
                if re.search(r"\((?:u8|s8|unsigned char|signed char)\s*\*\)\s*\(?$", pre):
                    return m.group(0)
                return f"((u8 *){m.group(1)}) {m.group(2)} "
            nb_txt = re.sub(
                rf"(?<![.\->\w])\b({re.escape(base)})\s*([+\-])\s*(?![=>+\-])",
                _guard_ptr_arith,
                nb_txt,
            )
        rewritten_any = True

    if not rewritten_any:
        out_cands = []
    else:
        prim_end = max((m.end() for m in re.finditer(r"^(?:typedef\s+[^;\n]+;|#endif)\s*$", nh, re.M)), default=0)
        if prim_end > 0:
            full_hdr = nh[:prim_end] + "\n\n" + "\n\n".join(struct_defs) + "\n" + nh[prim_end:]
        else:
            full_hdr = "\n\n".join(struct_defs) + "\n\n" + nh
        out_cands = [("auto_struct_synth", _join_top_fn(full_hdr, nsig, decls, nb_txt.splitlines(), tail))]

    # A6b: Global stride-array struct recovery:
    # `(*(T *)((s8 *)(((s32 *)((unsigned char *)&D_XXXXXXXX + (IDX * STRIDE)))) + (OFF)))` -> `D_XXXXXXXX[IDX].fOFF`
    ga_re = re.compile(
        r"\(\*\((u8|s8|u16|s16|u32|s32|f32)\s*\*\)\(\(s8 \*\)\(\(\(s32 \*\)\(\(unsigned char \*\)(&[A-Za-z_]\w*)\s*\+\s*\((.+?)\s*\*\s*(0x[0-9a-fA-F]+|\d+)\)\)\)\)\s*\+\s*\((0x[0-9a-fA-F]+|\d+)\)\)\)"
    )
    ga_m = ga_re.search(body_txt)
    if ga_m:
        ty, gsym_amp, idx_e, stride_s, off_s = ga_m.groups()
        gnm = gsym_amp[1:]
        stride = int(stride_s, 0)
        off = int(off_s, 0)
        tsz = _TYPE_SIZES.get(ty, 4)
        if 2 <= stride <= 0x2000 and 0 <= off and off + tsz <= stride:
            st_nm = f"_GArr_{gnm}"
            flds = []
            if off > 0:
                flds.append(f"    u8 _p0[{off}];")
            flds.append(f"    {ty} f{off:x};")
            rem = stride - off - tsz
            if rem > 0:
                flds.append(f"    u8 _p1[{rem}];")
            st_def = f"typedef struct {{\n" + "\n".join(flds) + f"\n}} {st_nm};"
            nh_ga = re.sub(
                rf"^extern\s+[^;\n]+\b{re.escape(gnm)}\b\s*;",
                f"{st_def}\nextern {st_nm} {gnm}[];",
                hdr,
                flags=re.M,
            )
            if nh_ga != hdr:
                nb_ga = body_txt[: ga_m.start()] + f"{gnm}[{idx_e.strip()}].f{off:x}" + body_txt[ga_m.end() :]
                out_cands.append((f"global_arr_stride_{gnm}", _join_top_fn(nh_ga, sig, decls, nb_ga.splitlines(), tail)))

    return out_cands


# ---------------------------------------------------------------------------
# A7: Load un-hoisting, int->float cast split, comparison flip, switch tail-unmerge
# ---------------------------------------------------------------------------
def _gen_unhoist_and_cf_candidates(src: str) -> list:
    parsed = _split_top_fn(src)
    if not parsed:
        return []
    hdr, sig, decls, body, tail = parsed
    body_txt = "\n".join(body)
    cands = []

    # 1) Int-to-float cast split: `var_f = (f32) (s32) (EXPR);` (fixes func_80048390!)
    i2f_re = re.compile(r"^([ \t]*)([A-Za-z_]\w*)\s*=\s*\(f32\)\s*\(s32\)\s*\(([^;\n]+)\)\s*;\s*$")
    for idx, ln in enumerate(body):
        m = i2f_re.match(ln)
        if m:
            ind, fvar, expr = m.groups()
            # Reuse an existing s32 temp if available, else declare a fresh one
            s32_temps = [re.match(r"^\s*s32\s+(temp_\w+)\s*;", d).group(1) for d in decls if re.match(r"^\s*s32\s+(temp_\w+)\s*;", d)]
            for tv in (s32_temps[:2] + ["_i2f_tmp"]):
                nd = list(decls)
                if tv == "_i2f_tmp":
                    nd.append(f"    s32 {tv};")
                nb = list(body)
                nb[idx : idx + 1] = [f"{ind}{tv} = (s32) ({expr});", f"{ind}{fvar} = (f32) {tv};"]
                cands.append((f"i2f_split_{tv}", _join_top_fn(hdr, sig, nd, nb, tail)))

    # 2) Single-use temp load un-hoisting / inlining (fixes ovl18_801629d0 & post-sched loads!)
    assign_re = re.compile(r"^([ \t]*)(temp_[A-Za-z0-9_]+)\s*=\s*([^;{}\n]+);\s*$")
    inline_pairs = []
    for idx, ln in enumerate(body):
        m = assign_re.match(ln)
        if not m:
            continue
        tv, rhs = m.group(2), m.group(3).strip()
        if "(" in rhs and re.search(r"\bfunc_|ovl\d+_", rhs):
            continue  # never inline a function call
        uses = len(re.findall(rf"\b{re.escape(tv)}\b", body_txt))
        # Never duplicate a memory-reading expression across 2+ uses (prevents double-load/double-decrement!)
        has_mem = ("*(" in rhs or "->" in rhs or "*" in rhs)
        if uses == 2 or (uses == 3 and not has_mem):
            inline_pairs.append((idx, tv, rhs))

    # Try inlining individually (up to 8) and all-at-once
    for idx, tv, rhs in inline_pairs[:8]:
        nb = list(body)
        nb.pop(idx)
        nb = [re.sub(rf"\b{re.escape(tv)}\b", f"({rhs})", l) for l in nb]
        cands.append((f"inline_{tv}", _join_top_fn(hdr, sig, decls, nb, tail)))
    if len(inline_pairs) >= 2:
        nb = list(body)
        drop = {x[0] for x in inline_pairs[:12]}
        rep = {x[1]: x[2] for x in inline_pairs[:12]}
        nb = [l for i, l in enumerate(nb) if i not in drop]
        for tv, rhs in rep.items():
            nb = [re.sub(rf"\b{re.escape(tv)}\b", f"({rhs})", l) for l in nb]
        cands.append(("inline_all_temps", _join_top_fn(hdr, sig, decls, nb, tail)))

    # 3) Flip comparison operand order (`A >= B` <-> `B <= A`, `A > B` <-> `B < A`)
    cmp_flips = [(">=", "<="), ("<=", ">="), (">", "<"), ("<", ">")]
    for idx, ln in enumerate(body):
        if "if (" not in ln:
            continue
        for op_a, op_b in cmp_flips:
            # Match simple `(LHS >= RHS)` without nested parens inside LHS/RHS
            cm = re.search(rf"\(([^()&|=<>]+?)\s+{re.escape(op_a)}\s+([^()&|=<>]+?)\)", ln)
            if cm:
                lhs, rhs = cm.group(1).strip(), cm.group(2).strip()
                nln = ln[:cm.start()] + f"({rhs} {op_b} {lhs})" + ln[cm.end():]
                nb = list(body)
                nb[idx] = nln
                cands.append((f"cmp_flip_{idx}", _join_top_fn(hdr, sig, decls, nb, tail)))
                break

    # 4) Switch tail-unmerger (fixes func_80071d28: `block_N: lhs = var; break;` + `goto block_N;`)
    if "switch (" in body_txt and "goto block_" in body_txt:
        lbl_re = re.compile(r"^(block_\d+):\s*$")
        for idx in range(len(body) - 2):
            lm = lbl_re.match(body[idx].strip())
            if not lm:
                continue
            lbl = lm.group(1)
            stmt1 = body[idx + 1].strip()
            stmt2 = body[idx + 2].strip()
            # Match `LHS = var_X;` followed by `break;`
            am = re.match(r"^([^;=]+?)\s*=\s*([A-Za-z_]\w*)\s*;$", stmt1)
            if am and stmt2 == "break;":
                lhs, vnm = am.group(1).strip(), am.group(2)
                nb = []
                i = 0
                changed = False
                while i < len(body):
                    if i == idx:
                        # Remove `block_N:` label, keep `lhs = vnm; break;`
                        changed = True
                        i += 1
                        continue
                    if body[i].strip() == f"goto {lbl};":
                        ind = body[i][: len(body[i]) - len(body[i].lstrip())]
                        nb.append(f"{ind}{lhs} = {vnm};")
                        nb.append(f"{ind}break;")
                        changed = True
                        i += 1
                        continue
                    nb.append(body[i])
                    i += 1
                if changed:
                    # Also simplify `vnm = LHS OP X; lhs = vnm;` -> `lhs OP= X;`
                    nb2 = []
                    j = 0
                    while j < len(nb):
                        if j + 1 < len(nb):
                            m1 = re.match(rf"^(\s*){re.escape(vnm)}\s*=\s*(.+?)\s*([|^&+])\s*([^;]+);\s*$", nb[j])
                            m2 = re.match(rf"^\s*{re.escape(lhs)}\s*=\s*{re.escape(vnm)}\s*;\s*$", nb[j + 1])
                            if m1 and m2:
                                ind, expr_l, op, expr_r = m1.groups()
                                nb2.append(f"{ind}{lhs} = ({expr_l}) {op} ({expr_r});")
                                j += 2
                                continue
                        nb2.append(nb[j])
                        j += 1
                    cands.append((f"unmerge_{lbl}", _join_top_fn(hdr, sig, decls, nb2, tail)))

    # 5) Strength-reduced GIV un-reduction (`i=0; g=0; do { ... i+=1; g+=K; } while (i < N);` -> `for`)
    m_giv = re.search(
        r"([ \t]*)([A-Za-z_]\w*)\s*=\s*0;\n\1([A-Za-z_]\w*)\s*=\s*0;\n\1do\s*\{\n(.*?)\n[ \t]*\2\s*\+=\s*1;\n[ \t]*\3\s*\+=\s*(0x[0-9a-fA-F]+|\d+);\n\1\}\s*while\s*\(([^;\n]+)\);",
        body_txt,
        re.S,
    )
    if m_giv:
        ind, iv, gv, inner, stride_s, cond = m_giv.groups()
        inner_new = re.sub(rf"\b{re.escape(gv)}\b", f"({iv} * {stride_s})", inner)
        inner_new_u8 = inner_new.replace("(*(s32 *)", "(*(u8 **)", 1)
        for tag, inn in (("giv_for", inner_new), ("giv_for_u8p", inner_new_u8)):
            rep = f"{ind}for ({iv} = 0; {cond}; {iv}++) {{\n{inn}\n{ind}}}"
            nb_txt = body_txt[: m_giv.start()] + rep + body_txt[m_giv.end() :]
            cands.append((tag, _join_top_fn(hdr, sig, decls, nb_txt.splitlines(), tail)))

    # 6) Loop countdown normalization: `v = N; do { ... v -= 1; } while (v != -1|0);`
    #    <-> `v = N + 1; while (v-- != 0)` / `for (v = 0; v < N + 1; v++)` (fixes ovl07_8016eb74!)
    m_cd = re.search(
        r"([ \t]*)([A-Za-z_]\w*)\s*=\s*(0x[0-9a-fA-F]+|\d+);\n\1do\s*\{\n(.*?)\n([ \t]*)\2\s*-=\s*1;\n\1\}\s*while\s*\(\s*\2\s*!=\s*(-1|0)\s*\);",
        body_txt,
        re.S,
    )
    if m_cd:
        ind, lv, n_s, inn, ind2, bound = m_cd.groups()
        n0 = int(n_s, 0)
        n1 = n0 + 1
        if bound == "-1":
            rep1 = f"{ind}{lv} = {n1};\n{ind}do {{\n{inn}\n{ind2}{lv} -= 1;\n{ind}}} while ({lv} != 0);"
            cands.append(("countdown_n1_ne0", _join_top_fn(hdr, sig, decls, (body_txt[:m_cd.start()] + rep1 + body_txt[m_cd.end():]).splitlines(), tail)))
        for tag_suf, nv in (("n1", n1), ("n0", n0)):
            rep2 = f"{ind}for ({lv} = {nv}; {lv} != 0; {lv}--) {{\n{inn}\n{ind}}}"
            cands.append((f"countdown_for_dn_{tag_suf}", _join_top_fn(hdr, sig, decls, (body_txt[:m_cd.start()] + rep2 + body_txt[m_cd.end():]).splitlines(), tail)))
            rep3 = f"{ind}{lv} = {nv};\n{ind}while ({lv}-- != 0) {{\n{inn}\n{ind}}}"
            cands.append((f"countdown_postdec_{tag_suf}", _join_top_fn(hdr, sig, decls, (body_txt[:m_cd.start()] + rep3 + body_txt[m_cd.end():]).splitlines(), tail)))
            rep4 = f"{ind}for ({lv} = 0; {lv} < {nv}; {lv}++) {{\n{inn}\n{ind}}}"
            cands.append((f"countdown_for_up_{tag_suf}", _join_top_fn(hdr, sig, decls, (body_txt[:m_cd.start()] + rep4 + body_txt[m_cd.end():]).splitlines(), tail)))

    # 7) Post-increment pointer-field while test (`p += 1; } while (p->f & M);` -> `} while ((p++)->f & M);` / `(++p)->f & M`, fixes ovl14_80162d04!)
    m_pi = re.search(
        r"([ \t]*)([A-Za-z_]\w*)\s*\+=\s*1;\n([ \t]*)\}\s*while\s*\(\s*\2->([A-Za-z_]\w+)([^;\n]*)\);",
        body_txt,
    )
    if m_pi:
        ind1, pvar, ind2, fld, rest = m_pi.groups()
        for tag, expr in (
            ("while_postinc", f"({pvar}++)->{fld}{rest}"),
            ("while_preinc", f"(++{pvar})->{fld}{rest}"),
        ):
            nb_pi = body_txt[:m_pi.start()] + f"{ind2}}} while ({expr});" + body_txt[m_pi.end():]
            cands.append((tag, _join_top_fn(hdr, sig, decls, nb_pi.splitlines(), tail)))

    # 8) Symbolize raw numeric ROM/RAM pointer derefs (`*(T *)0x80XXXXXX` -> `extern T D_80XXXXXX;`!)
    #    GCC 2.8.1 uses `$at` for raw numeric addresses vs `$v0/$v1` via %hi/%lo for extern symbols (fixes ovl31_8016403c!)
    raw_ptrs = list(re.finditer(r"\*\(\s*(u8|s8|u16|s16|u32|s32|f32)\s*\*\s*\)\s*(0x80[0-9A-Fa-f]{6})\b", body_txt))
    if raw_ptrs:
        nh_r = hdr
        nb_r = body_txt
        added = set()
        for rm in raw_ptrs:
            ty_r, addr_s = rm.group(1), rm.group(2)
            addr_i = int(addr_s, 16)
            sym_r = f"D_{addr_i:08x}"
            if sym_r not in added and not re.search(rf"\b{sym_r}\b", nh_r):
                nh_r = nh_r + f"\nextern {ty_r} {sym_r};"
                added.add(sym_r)
            nb_r = nb_r.replace(rm.group(0), sym_r)
        if nb_r != body_txt:
            cands.append(("raw_addr_extern", _join_top_fn(nh_r, sig, decls, nb_r.splitlines(), tail)))

    # 9) m2c sign-bit & flag ternary recovery (fixes func_80081de8!):
    #    a) `(1 - (((u16) (EXPR) >> 0xF) * 2)) * VAL` -> `(((s16)(EXPR) < 0) ? -(VAL) : (VAL))`
    m_sb = re.search(r"\(1\s*-\s*\(\(\(u16\)\s*(.+?)\s*>>\s*0xF\)\s*\*\s*2\)\)\s*\*\s*([^,;\n]+)", body_txt)
    if m_sb:
        ex_x, ex_y = m_sb.group(1).strip(), m_sb.group(2).strip()
        # Strip one unbalanced trailing `)` if captured from call arg list
        while ex_y.count(")") > ex_y.count("(") and ex_y.endswith(")"):
            ex_y = ex_y[:-1]
        end_pos = m_sb.start(2) + len(ex_y)
        nb_sb = body_txt[:m_sb.start()] + f"(((s16)({ex_x}) < 0) ? -({ex_y}) : ({ex_y}))" + body_txt[end_pos:]
        cands.append(("signbit_ternary", _join_top_fn(hdr, sig, decls, nb_sb.splitlines(), tail)))

    #    b) `(((u32) (X & MASK) >> SHIFT) * K) + C` -> `((X & MASK) ? (K + C) : C)`
    m_fl = re.search(r"\(\(\(u32\)\s*\(([^()\n]+?\s*&\s*(?:0x[0-9a-fA-F]+|\d+))\)\s*>>\s*(?:0x[0-9a-fA-F]+|\d+)\)\s*\*\s*(0x[0-9a-fA-F]+|\d+)\)\s*\+\s*(0x[0-9a-fA-F]+|\d+)", body_txt)
    if m_fl:
        cond_f, k_s, c_s = m_fl.groups()
        kv, cv = int(k_s, 0), int(c_s, 0)
        nb_fl = body_txt[:m_fl.start()] + f"(({cond_f}) ? {kv + cv} : {cv})" + body_txt[m_fl.end():]
        cands.append(("flag_ternary", _join_top_fn(hdr, sig, decls, nb_fl.splitlines(), tail)))

    return cands


# ---------------------------------------------------------------------------
# Main Tier A runner (greedy monotonic deterministic pipeline)
# ---------------------------------------------------------------------------
def run_tier_a(
    base_c: str,
    vma: int,
    size: int,
    sec: str,
    fn_name: str,
    profile: str = None,
    rodata_vma: int = None,
    rodata_size: int = None,
    tmp_dir: str = None,
) -> dict:
    """Run all Tier A deterministic passes; returns best candidate, profile, eval_res, and trace."""
    group = bo.group_from_section(sec)
    words = bo.get_retail_words(vma, size, sec)
    fp = bo.fingerprint_profiles(words, sec)
    ro_info = bo.detect_retail_rodata_floats(vma, words, group)
    abi_db = bo.get_zero_peek_abi_db(group)

    own_td = None
    if tmp_dir is None:
        own_td = tempfile.TemporaryDirectory(prefix=f"tiera_{fn_name}_")
        tmp_dir = own_td.name
    c_path = os.path.join(tmp_dir, "cand.c")
    o_path = os.path.join(tmp_dir, "cand.o")
    compiles = [0]

    def _eval(code: str, prof: str):
        compiles[0] += 1
        with open(c_path, "w") as f:
            f.write(code)
        return bo.eval_candidate_zero_peek(
            vma, size, c_path, o_path=o_path,
            profile=prof, sec=sec,
            rodata_vma=rodata_vma, rodata_size=rodata_size,
            compute_aligned=(size <= 1600), check_hygiene=False,
        )

    # A1: Initial profile, directives, and unconditional overflowing-store fix
    cur_c = _apply_rodata_directive(_apply_fpu_intrinsics(base_c, fp), ro_info)
    profs_to_try = ([profile] if profile else []) + [p for p in fp["profiles"] if p != profile]
    best_prof = profs_to_try[0]
    best_c = cur_c
    best_r = _eval(best_c, best_prof)
    best_sc = _score_res(best_r)
    trace = [f"init({best_prof}): dw={best_r.get('dw')} sz_diff={best_r.get('size_diff')}"]

    # Also test original base_c if directives broke compile
    if not best_r.get("ok") and cur_c != base_c:
        r0 = _eval(base_c, best_prof)
        if _score_res(r0) < best_sc:
            best_c, best_r, best_sc = base_c, r0, _score_res(r0)

    # Always apply deterministic overflowing-store fix first (e.g. *(u8*)=0x100 is always an m2c truncation bug!)
    ov_c = _fix_overflowing_stores(best_c)
    seed_pool = [(best_sc, best_c, best_r, "base")]
    if ov_c != best_c:
        r_ov = _eval(ov_c, best_prof)
        if r_ov.get("ok"):
            sc_ov = _score_res(r_ov)
            # Replace seed pool primary with overflow-fixed code if aligned_dw improved or stayed close
            if sc_ov < best_sc or r_ov["aligned_dw"] <= best_r["aligned_dw"]:
                best_c, best_r, best_sc = ov_c, r_ov, sc_ov
                seed_pool = [(sc_ov, ov_c, r_ov, "ovf_store")]
                trace.append(f"A5_ovf -> dw={r_ov['dw']} al={r_ov['aligned_dw']} szd={r_ov['size_diff']}")
            else:
                seed_pool.append((sc_ov, ov_c, r_ov, "ovf_store"))

    # A0: Also test native IR-level m2c re-decompilation with zero-peeking inferred structs + ABI!
    try:
        import ir_context_m2c as irm
        if not _is_win(best_r) and best_r.get("dw", 999) >= 4:
            ir_cands = irm.run_m2c_with_inferred_context(vma, size, sec, fn_name, tmp_dir=tmp_dir, timeout_s=5.0)
            for tag, code in ir_cands:
                code = _apply_rodata_directive(_apply_fpu_intrinsics(code, fp), ro_info)
                r_ir = _eval(code, best_prof)
                if r_ir.get("ok"):
                    sc_ir = _score_res(r_ir)
                    seed_pool.append((sc_ir, code, r_ir, tag))
                    if sc_ir < best_sc:
                        best_c, best_r, best_sc = code, r_ir, sc_ir
                        trace.append(f"A0_{tag} -> dw={r_ir['dw']} op={r_ir['op_dw']} al={r_ir['aligned_dw']} szd={r_ir['size_diff']}")
                        if _is_win(r_ir):
                            break
    except Exception:
        pass

    # Try fingerprinted profiles
    for p in profs_to_try[1:]:
        r = _eval(best_c, p)
        sc = _score_res(r)
        if sc < best_sc:
            best_prof, best_r, best_sc = p, r, sc
            trace.append(f"profile->{p}: dw={r['dw']} sz_diff={r['size_diff']}")
            if _is_win(r):
                break

    def _try_batch(stage: str, cand_list: list):
        nonlocal best_c, best_r, best_sc
        if _is_win(best_r):
            return
        seen = {best_c}
        for tag, code in cand_list:
            if code in seen:
                continue
            seen.add(code)
            r = _eval(code, best_prof)
            sc = _score_res(r)
            if sc < best_sc:
                best_c, best_r, best_sc = code, r, sc
                trace.append(f"{stage}:{tag} -> dw={r['dw']} op={r['op_dw']} al={r['aligned_dw']} szd={r['size_diff']}")
                if _is_win(r):
                    return

    # Run ABI + stack-frame + stack-struct across seed_pool (fixes coupled length shifts like ovl14_801640a0!)
    if not _is_win(best_r):
        # Build zero-peek vma->name map from abi_db/functions.json to detect retail s16/u16 return extensions
        subword_rets = {}
        try:
            import global_struct_db as gsd
            v2n = {
                (int(f["vma"], 0) if isinstance(f["vma"], str) else int(f["vma"])): f["name"]
                for f in gsd._load_all_functions()
                if gsd._is_in_group_blobs(f, group)
            }
            subword_rets = _detect_retail_subword_ret_callees(words, vma, v2n)
        except Exception:
            pass
        abi_cands = []
        for _, sc_code, _, s_tag in seed_pool:
            for tag, code in _gen_abi_candidates(sc_code, abi_db, fn_name, subword_rets=subword_rets):
                abi_cands.append((f"{s_tag}+{tag}", code))
        _try_batch("A3_abi", abi_cands)

    if not _is_win(best_r):
        # A4: Stack-struct & split spXX[] arrays FIRST (fixes real semantic frame size before synthetic _stk_pad!)
        dinfo = bo.classify_binary_diff(best_r) if best_r.get("ok") else {}
        _try_batch("A4_stk", _gen_stack_struct_candidates(best_c, dinfo.get("frame_delta", 0)))

    if not _is_win(best_r):
        # A2: Stack frame delta & stack-var decl-order swaps (runs even when frame_delta == 0 for &spXX offset fixes!)
        dinfo = bo.classify_binary_diff(best_r) if best_r.get("ok") else {}
        _try_batch("A2_frame", _gen_frame_pad_candidates(best_c, dinfo.get("frame_delta", 0)))

    if not _is_win(best_r):
        # A6_pre BEFORE A5_sign: un-split coupled loop shadow pointers (`var_a1 = var_a0 + K`, fixes func_80052e58 dw->0!)
        # and fold split global bases (`&D_... + 0x6000`) BEFORE sign flips can distort offsets!
        fold_c = _fold_split_global_bases(best_c)
        a6_pre = []
        if fold_c != best_c:
            a6_pre.append(("fold_split_gbase", fold_c))
            a6_pre.extend(_synthesize_structs(fold_c))
        a6_pre.extend(_gen_coupled_loop_ptr_candidates(best_c))
        if a6_pre:
            _try_batch("A6_pre", a6_pre)

    if not _is_win(best_r):
        # A5b: Signedness & width fixes guided by binary diff
        dinfo = bo.classify_binary_diff(best_r) if best_r.get("ok") else {}
        _try_batch("A5_sign", _gen_sign_width_candidates(best_c, dinfo))

    if not _is_win(best_r):
        # A7: Un-hoisting, int->float split, comparison flip, switch tail-unmerge
        _try_batch("A7_cf", _gen_unhoist_and_cf_candidates(best_c))

    if not _is_win(best_r):
        # A6: Automatic typedef struct synthesis (TBAA / MEM_IN_STRUCT_P)
        struct_cands = _synthesize_structs(best_c)
        _try_batch("A6_struct", struct_cands)

    # Re-check ABI & stack frame delta/order after A4/A6/A7
    if not _is_win(best_r) and best_r.get("ok"):
        dinfo = bo.classify_binary_diff(best_r)
        _try_batch("A2_frame2", _gen_frame_pad_candidates(best_c, dinfo.get("frame_delta", 0)))

    if not _is_win(best_r):
        _try_batch("A7_cf2", _gen_unhoist_and_cf_candidates(best_c))

    if own_td is not None:
        own_td.cleanup()

    return {
        "matched": _is_win(best_r),
        "code": best_c,
        "profile": best_prof,
        "eval": best_r,
        "rodata_vma": best_r.get("matched_ro_vma") or rodata_vma,
        "rodata_size": best_r.get("rodata_len", 0) if best_r.get("ok") else 0,
        "compiles": compiles[0],
        "trace": trace,
    }


if __name__ == "__main__":
    import glob, json
    # Smoke-test Tier A on our 7 concrete examples from m2c baselines!
    targets = [
        (".ovl01.text1", "0x80035c9c", 288, "func_80035c9c"),
        (".ovl14.text",  "0x801640a0", 244, "ovl14_801640a0"),
        (".ovl18.text",  "0x801629d0", 132, "ovl18_801629d0"),
        (".ovl01.text1", "0x80048390", 156, "func_80048390"),
        (".ovl11.text",  "0x80167ba4", 228, "ovl11_80167ba4"),
        (".ovl01.text1", "0x80071d28", 116, "func_80071d28"),
        (".ovl01.text1", "0x8007d9e0", 208, "func_8007d9e0"),
    ]
    m2c_base = {}
    for d in sorted(glob.glob(str(bo.DECOMP_DIR / "build" / "m2c_*"))):
        for fn in ("m2c_synthesized.json", "near_misses.json"):
            p = os.path.join(d, fn)
            if os.path.exists(p):
                data = json.load(open(p))
                items = data.values() if isinstance(data, dict) else data
                for it in items:
                    if isinstance(it, dict) and it.get("vma") and it.get("section") and it.get("standalone_c"):
                        m2c_base.setdefault((it["section"], it["vma"].lower()), it)

    for sec, vma_s, sz, nm in targets:
        b = m2c_base.get((sec, vma_s))
        if not b:
            print(f"{nm}: no m2c base")
            continue
        res = run_tier_a(b["standalone_c"], int(vma_s, 16), sz, sec, nm)
        print(f"{nm:18s} | matched={str(res['matched']):5s} | dw {b.get('dw')} -> {res['eval'].get('dw')} (szd={res['eval'].get('size_diff')}) | compiles={res['compiles']:2d} | {' ; '.join(res['trace'])}")
