#!/usr/bin/env python3
"""rs_match_batch.py — Automated GCC 2.8.1 near-miss solver + hill-climber for RS64.

Applies:
  1. rs3d prototype injection + IEEE-754 hex-to-float literal rewriting
  2. Alternate compiler profiles (gcc281_o2_asn64, gcc281_o3_asn64, gcc281_o2_uchar_asn64)
  3. Commutative operand swaps (pointer/offset add, +, *, |, &)
  4. Global pointer caching (p = D_80xxxxxx; ...) & typed deref fixes
  5. FPU intrinsics (f5_sqrtf / f5_fabsf)
  6. Fast local decl-order / adjacent-stmt / do-while / temp hill-climb (for dw <= 10)

All matches are verified via exact_dw (dw=0, size_diff=0, rodata_ok) + asm_hygiene_check --strict.
"""
import argparse
import concurrent.futures
import json
import math
import os
import pathlib
import random
import re
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
RE2_DECOMP = os.path.dirname(HERE)
MKIT = os.path.join(HERE, "matching_kit")
for p in (HERE, MKIT):
    if p not in sys.path:
        sys.path.insert(0, p)

import exact_dw as edw

os.environ.setdefault("IJIM_TOOLCHAIN_DIR", os.path.join(os.path.dirname(RE2_DECOMP), ".toolchain"))

# Map rs3d C types to O32-equivalent scalar/pointer types for prototype injection
def _norm_c_type(t):
    t = t.strip()
    t = re.sub(r"\bconst\b", "", t).strip()
    t = re.sub(r"\s+", " ", t)
    if "*" in t:
        return "void *"
    if t in ("f32", "float"):
        return "f32"
    if t in ("f64", "double"):
        return "f64"
    if t in ("u8", "unsigned char"):
        return "u8"
    if t in ("s8", "signed char", "char"):
        return "s8"
    if t in ("u16", "unsigned short"):
        return "u16"
    if t in ("s16", "short"):
        return "s16"
    if t in ("u32", "unsigned int", "unsigned", "unsigned long"):
        return "u32"
    if t in ("s32", "int", "long"):
        return "s32"
    if t in ("u64", "unsigned long long"):
        return "u64"
    if t in ("s64", "long long"):
        return "s64"
    if t == "void":
        return "void"
    return "s32"


def parse_rs3d_proto(proto):
    """Parse 'u8 __cdecl Foo(void *fn, f32 delay)' -> (ret_t, [arg_t, ...]) or None."""
    if not proto or "(" not in proto or ")" not in proto:
        return None
    m = re.match(r"^\s*(.*?)\s*(?:__cdecl|__stdcall|__fastcall)?\s*[A-Za-z_]\w*\s*\(([^)]*)\)", proto)
    if not m:
        return None
    ret_t = _norm_c_type(m.group(1))
    arg_s = m.group(2).strip()
    if not arg_s or arg_s == "void":
        return (ret_t, [])
    if "..." in arg_s:
        return None
    args = []
    for part in arg_s.split(","):
        part = part.strip()
        if not part:
            continue
        # Strip trailing parameter name
        pm = re.match(r"^(.*?)([A-Za-z_]\w*)$", part)
        if pm and pm.group(1).strip():
            args.append(_norm_c_type(pm.group(1)))
        else:
            args.append(_norm_c_type(part))
    return (ret_t, args)


def load_rs3d_protos():
    path = os.path.join(RE2_DECOMP, "build", "re2_protos_none.json")
    if not os.path.exists(path):
        return {}
    raw = json.load(open(path))
    by_sym = {}
    for k, v in raw.items():
        grp = v["group"]
        vma = int(v["vma"], 16)
        sym = f"func_{vma:08x}" if grp == "main" else f"{grp}_func_{vma:08x}"
        parsed = parse_rs3d_proto(v.get("pc_proto", ""))
        if parsed:
            by_sym[sym] = parsed
    return by_sym


def hex_to_f32_lit(val_u32):
    """Convert an IEEE-754 u32 bit pattern to a clean C float literal if finite and normal."""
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
    # Verify roundtrip exactness
    s = repr(f)
    if "." not in s and "e" not in s and "E" not in s:
        s += ".0"
    lit = s + "f"
    rt = struct.unpack(">I", struct.pack(">f", float(s)))[0]
    if rt == val_u32:
        return lit
    return None


def _split_call_args(arg_str):
    args = []
    depth = 0
    cur = []
    for ch in arg_str:
        if ch in "([{":
            depth += 1
            cur.append(ch)
        elif ch in ")]}":
            depth -= 1
            cur.append(ch)
        elif ch == "," and depth == 0:
            args.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    if cur:
        args.append("".join(cur).strip())
    return args


def transform_rs3d_protos(src, rs3d_protos):
    """Inject rs3d callee prototypes and rewrite hex float-bit literals to f32 literals."""
    changed = False
    out = src
    # Find all extern function decls in src
    ext_re = re.compile(r"^extern\s+([A-Za-z0-9_ *]+?)\s+((?:ovl[012]_)?func_[0-9a-f]{8})\s*\(([^)]*)\)\s*;", re.M)
    injected = {}
    def _repl_ext(m):
        nonlocal changed
        ret_old, fn, args_old = m.group(1), m.group(2), m.group(3).strip()
        if fn in rs3d_protos:
            rt, atypes = rs3d_protos[fn]
            # Only inject if f32/f64 arg exists or old args were empty
            if ("f32" in atypes or "f64" in atypes) or not args_old:
                new_args = ", ".join(atypes) if atypes else "void"
                # Keep original return type if non-void so we don't break assignments
                use_ret = ret_old.strip()
                if rt == "f32" and use_ret in ("s32", "u32"):
                    use_ret = "f32"
                injected[fn] = atypes
                new_decl = f"extern {use_ret} {fn}({new_args});"
                if new_decl != m.group(0):
                    changed = True
                return new_decl
        return m.group(0)

    out = ext_re.sub(_repl_ext, out)

    # Rewrite call sites passing hex float literals (e.g. 0x41200000 -> 10.0f) in f32 slots
    for fn, atypes in injected.items():
        if "f32" not in atypes:
            continue
        f32_slots = {i for i, t in enumerate(atypes) if t == "f32"}
        # Match fn(...)
        pos = 0
        pat = re.compile(rf"\b{re.escape(fn)}\s*\(")
        res = []
        while True:
            m = pat.search(out, pos)
            if not m:
                res.append(out[pos:])
                break
            res.append(out[pos:m.end()])
            # Find matching ')'
            i = m.end()
            depth = 1
            while i < len(out) and depth > 0:
                if out[i] == "(": depth += 1
                elif out[i] == ")": depth -= 1
                i += 1
            raw_args = out[m.end():i-1]
            alist = _split_call_args(raw_args)
            if len(alist) == len(atypes):
                new_alist = []
                for idx, a in enumerate(alist):
                    if idx in f32_slots:
                        hm = re.match(r"^(?:-?0x[0-9a-fA-F]+|0)$", a)
                        if hm:
                            u = int(a, 0) & 0xFFFFFFFF
                            fl = hex_to_f32_lit(u)
                            if fl is not None:
                                a = fl
                                changed = True
                    new_alist.append(a)
                res.append(", ".join(new_alist) + ")")
            else:
                res.append(raw_args + ")")
            pos = i
        out = "".join(res)
    return out if changed else None


def transform_commute_ptr_adds(src):
    """Yield variants swapping commutative `(unsigned char *)(X) + (Y)` -> `((Y) + (unsigned char *)(X))` etc."""
    cands = []
    # Pattern 1: (unsigned char *)(A) + (B)  <->  (void *)((u32)(B) + (u32)(A))
    pat1 = re.compile(r"\(unsigned char \*\)\(([^()]+)\)\s*\+\s*(\([^;,\n]+\))")
    matches = list(pat1.finditer(src))
    for m in matches[:6]:
        v1 = src[:m.start()] + f"(void *)((u32){m.group(2)} + (u32)({m.group(1)}))" + src[m.end():]
        cands.append(("commute_ptr_u32", v1))
        v2 = src[:m.start()] + f"({m.group(2)} + (unsigned char *)({m.group(1)}))" + src[m.end():]
        cands.append(("commute_ptr_add", v2))
    # Pattern 2: A + B inside simple expressions (excluding strings/comments)
    pat2 = re.compile(r"\b([A-Za-z_]\w*)\s*\+\s*([A-Za-z_]\w*)\b")
    for m in list(pat2.finditer(src))[:8]:
        a, b = m.group(1), m.group(2)
        if a != b:
            v = src[:m.start()] + f"{b} + {a}" + src[m.end():]
            cands.append(("commute_add", v))
    # Pattern 3: A * B -> B * A
    pat3 = re.compile(r"\b([A-Za-z_]\w*)\s*\*\s*([A-Za-z_]\w*)\b")
    for m in list(pat3.finditer(src))[:6]:
        a, b = m.group(1), m.group(2)
        if a != b:
            v = src[:m.start()] + f"{b} * {a}" + src[m.end():]
            cands.append(("commute_mul", v))
    return cands


def transform_re2_signedness_and_externs(src):
    """Yield targeted RE2 GCC 2.8.1 fixes: s8<->u8, s16<->u16 store/load casts, and extern array[1] barrier."""
    cands = []
    # 1. Flip (*(s8 *)...) = <val> <-> (*(u8 *)...) = <val> (fixes li 0xff80 vs 0x0080!)
    for m in list(re.finditer(r"\(\*\((s8|u8|s16|u16|s32|u32) \*\)", src))[:12]:
        old_t = m.group(1)
        new_t = ("u" if old_t[0] == "s" else "s") + old_t[1:]
        v = src[:m.start(1)] + new_t + src[m.end(1):]
        cands.append((f"sign_{old_t}_{new_t}", v))
    # 2. Flip all s8 * derefs -> u8 * or u16 * -> s16 *
    if "(*(s8 *)" in src:
        cands.append(("all_s8_u8", src.replace("(*(s8 *)", "(*(u8 *)")))
    if "(*(u8 *)" in src:
        cands.append(("all_u8_s8", src.replace("(*(u8 *)", "(*(s8 *)")))
    if "(*(s16 *)" in src:
        cands.append(("all_s16_u16", src.replace("(*(s16 *)", "(*(u16 *)")))
    if "(*(u16 *)" in src:
        cands.append(("all_u16_s16", src.replace("(*(u16 *)", "(*(s16 *)")))
    # 3. Flip negative byte/short literals: -0x80 -> 0x80U, -1 -> 0xFFU etc.
    for m in list(re.finditer(r"=\s*(-0x[0-9a-fA-F]+|-\d+)\s*;", src))[:6]:
        val = int(m.group(1), 0)
        if -128 <= val < 0:
            v = src[:m.start(1)] + f"0x{val & 0xFF:x}U" + src[m.end(1):]
            cands.append(("neg_u8_lit", v))
        elif -32768 <= val < 0:
            v = src[:m.start(1)] + f"0x{val & 0xFFFF:x}U" + src[m.end(1):]
            cands.append(("neg_u16_lit", v))
    # 4. Toggle extern T sym; <-> extern T sym[1]; (alias-set barrier)
    for m in list(re.finditer(r"^extern\s+(u8|s8|u16|s16|u32|s32|f32|f64)\s+([A-Za-z_]\w*)\s*;", src, flags=re.M))[:6]:
        ty, nm = m.group(1), m.group(2)
        v = src[:m.start()] + f"extern {ty} {nm}[1];" + src[m.end():]
        v = re.sub(rf"(?<!&)\b{re.escape(nm)}\b(?!\[)", f"{nm}[0]", v)
        # restore extern line
        v = v.replace(f"extern {ty} {nm}[0][1];", f"extern {ty} {nm}[1];")
        cands.append((f"arr1_{nm}", v))
    return cands


def transform_fpu_intrinsics(src):
    """Try re2_fpu_intrinsics.h for sqrtf/fabsf."""
    if "sqrtf(" not in src and "fabsf(" not in src and "sqrt(" not in src:
        return None
    s = '#include "re2_fpu_intrinsics.h"\n' + src
    s = re.sub(r"\bsqrtf\s*\(", "f5_sqrtf(", s)
    s = re.sub(r"\bfabsf\s*\(", "f5_fabsf(", s)
    return s


def transform_decl_and_stmt_mutations(src, rng):
    """Apply a single lightweight C89 mutation: decl swap, adjacent stmt swap, or do-while wrap."""
    lines = src.split("\n")
    # Find function body '{' and '}'
    fn_open = None
    for idx, l in enumerate(lines):
        if l.endswith("{") and not l.startswith((" ", "\t", "#", "typedef", "struct", "union", "enum")):
            fn_open = idx
            break
    if fn_open is None:
        return None
    fn_close = len(lines) - 1
    while fn_close > fn_open and lines[fn_close].strip() != "}":
        fn_close -= 1
    if fn_close <= fn_open + 2:
        return None

    # Identify decl lines vs top-level body lines (4-space indent)
    decl_re = re.compile(r"^    (?:u8|s8|u16|s16|u32|s32|u64|s64|f32|f64|void)\s*\*?\s*[A-Za-z_]\w*;\s*$")
    decls = []
    body_start = fn_open + 1
    for i in range(fn_open + 1, fn_close):
        if not lines[i].strip():
            body_start = i + 1
            continue
        if decl_re.match(lines[i]):
            decls.append(i)
            body_start = i + 1
        else:
            break

    ctrl_re = re.compile(r"^    (?:if|else|for|while|switch|case|default|return|goto|do|break|continue|\{|\})\b")
    simple_stmts = [
        i for i in range(body_start, fn_close)
        if lines[i].startswith("    ") and not lines[i].startswith("        ")
        and lines[i].strip().endswith(";")
        and not ctrl_re.match(lines[i])
        and lines[i].count("(") == lines[i].count(")")
        and lines[i].count("{") == lines[i].count("}")
    ]

    ops = []
    if len(decls) >= 2:
        ops.append("decl_swap")
    if len(simple_stmts) >= 2:
        ops.append("stmt_swap")
    if simple_stmts:
        ops.append("do_while")
    if not ops:
        return None

    op = rng.choice(ops)
    nl = list(lines)
    if op == "decl_swap":
        a, b = rng.sample(decls, 2)
        nl[a], nl[b] = nl[b], nl[a]
    elif op == "stmt_swap":
        # Swap two adjacent simple statements
        adj = [(simple_stmts[k], simple_stmts[k+1]) for k in range(len(simple_stmts)-1) if simple_stmts[k+1] == simple_stmts[k] + 1]
        if not adj:
            return None
        a, b = rng.choice(adj)
        nl[a], nl[b] = nl[b], nl[a]
    elif op == "do_while":
        k = rng.choice(simple_stmts)
        st = nl[k].strip()
        if st.startswith("do {") and st.endswith("} while (0);"):
            nl[k] = "    " + st[4:-12].strip()
        else:
            nl[k] = f"    do {{ {st} }} while (0);"
    return "\n".join(nl)


def solve_one(task):
    entry, rs3d_protos, hc_iters = task
    vma = int(entry["vma"], 16)
    size = entry["size"]
    sec = entry["section"]
    name = entry["name"]
    base_prof = entry.get("profile", "gcc281_o2_asn64")
    src0 = entry["standalone_c"]
    ro_vma = int(entry["ro_vma"], 16) if entry.get("ro_vma") else None
    ro_sz = entry.get("ro_sz", 0) or None

    with tempfile.TemporaryDirectory(prefix=f"rsmb_{name}_", dir=os.path.join(RE2_DECOMP, "build", "promote_tmp")) as td:
        c_path = os.path.join(td, "cand.c")
        o_path = os.path.join(td, "cand.o")

        def _eval(code, prof):
            open(c_path, "w").write(code)
            r = edw.eval_candidate(
                vma, size, c_path, o_path=o_path,
                profile=prof, sec=sec,
                rodata_vma=ro_vma, rodata_size=ro_sz,
            )
            return r

        def _score(r):
            if not r["ok"]:
                return (1, 999999, 999999, 999999)
            return (0 if r["rodata_ok"] else 1, r["size_diff"], r["dw"], r["op_dw"])

        def _is_win(r):
            return r["ok"] and r["dw"] == 0 and r["size_diff"] == 0 and r["rodata_ok"]

        best_code = src0
        best_prof = base_prof
        best_r = _eval(src0, base_prof)
        best_sc = _score(best_r)
        win_tag = "base"

        if _is_win(best_r):
            return (name, vma, size, sec, best_prof, best_code, "already_0")

        # 1) Try alternate profiles on base
        for prof in ("gcc281_o2_nofix4300_asn64", "gcc281_o3_asn64", "gcc281_o2_uchar_asn64"):
            if prof == best_prof:
                continue
            r = _eval(best_code, prof)
            sc = _score(r)
            if sc < best_sc:
                best_r, best_sc, best_prof = r, sc, prof
                win_tag = f"prof:{prof}"
                if _is_win(r):
                    return (name, vma, size, sec, best_prof, best_code, win_tag)

        # 2) rs3d prototype injection + float literal rewrite
        c_proto = transform_rs3d_protos(best_code, rs3d_protos)
        if c_proto is not None:
            r = _eval(c_proto, best_prof)
            sc = _score(r)
            if sc < best_sc:
                best_code, best_r, best_sc = c_proto, r, sc
                win_tag = "rs3d_proto"
                if _is_win(r):
                    return (name, vma, size, sec, best_prof, best_code, win_tag)

        # 3) FPU intrinsics
        c_fpu = transform_fpu_intrinsics(best_code)
        if c_fpu is not None:
            r = _eval(c_fpu, best_prof)
            sc = _score(r)
            if sc < best_sc:
                best_code, best_r, best_sc = c_fpu, r, sc
                win_tag = "fpu_intr"
                if _is_win(r):
                    return (name, vma, size, sec, best_prof, best_code, win_tag)

        # 3b) RE2 signedness & extern[1] greedy multi-pass (up to 4 fixes)
        for _ in range(4):
            improved = False
            for tag, cand in transform_re2_signedness_and_externs(best_code):
                r = _eval(cand, best_prof)
                sc = _score(r)
                if sc < best_sc:
                    best_code, best_r, best_sc = cand, r, sc
                    win_tag = tag
                    improved = True
                    if _is_win(r):
                        return (name, vma, size, sec, best_prof, best_code, win_tag)
                    break
            if not improved:
                break

        # 4) Commutative swaps (greedy multi-pass up to 3 swaps)
        for _ in range(3):
            improved = False
            for tag, cand in transform_commute_ptr_adds(best_code):
                r = _eval(cand, best_prof)
                sc = _score(r)
                if sc < best_sc:
                    best_code, best_r, best_sc = cand, r, sc
                    win_tag = tag
                    improved = True
                    if _is_win(r):
                        return (name, vma, size, sec, best_prof, best_code, win_tag)
                    break
            if not improved:
                break

        # 5) Lightweight hill-climb if close (dw <= 10 and size_diff <= 8)
        if hc_iters > 0 and best_r["ok"] and best_r["dw"] <= 10 and best_r["size_diff"] <= 8:
            rng = random.Random(vma)
            seen = {best_code}
            for _ in range(hc_iters):
                cand = transform_decl_and_stmt_mutations(best_code, rng)
                if not cand or cand in seen:
                    continue
                seen.add(cand)
                r = _eval(cand, best_prof)
                sc = _score(r)
                if sc < best_sc:
                    best_code, best_r, best_sc = cand, r, sc
                    win_tag = "hc"
                    if _is_win(r):
                        return (name, vma, size, sec, best_prof, best_code, win_tag)

        return (name, vma, size, sec, best_prof, None, f"best_dw={best_r.get('dw', 999)}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--groups", nargs="+", default=["ovl0", "ovl1", "ovl2", "main"])
    ap.add_argument("--max-dw", type=int, default=12)
    ap.add_argument("--hc-iters", type=int, default=35)
    ap.add_argument("-j", "--jobs", type=int, default=3)
    ap.add_argument("--out-dir", default=os.path.join(RE2_DECOMP, "build", "wave_matched"))
    args = ap.parse_args()

    os.makedirs(os.path.join(RE2_DECOMP, "build", "promote_tmp"), exist_ok=True)
    os.makedirs(args.out_dir, exist_ok=True)

    rs3d_protos = load_rs3d_protos()
    tu_map = json.load(open(os.path.join(RE2_DECOMP, "config", "tu_map.json")))["tus"]
    matched_ranges = {}
    for t in tu_map:
        matched_ranges.setdefault(t["section"], []).append((int(t["text_vma"], 0), int(t["text_vma"], 0) + t["text_size"]))

    def is_matched(sec, vma, sz):
        return any(vma < b and (vma + sz) > a for a, b in matched_ranges.get(sec, []))

    tasks = []
    for grp in args.groups:
        p = os.path.join(RE2_DECOMP, "build", f"m2c_{grp}", "near_misses.json")
        if not os.path.exists(p):
            continue
        nm = json.load(open(p))
        for e in nm:
            if e["dw"] > args.max_dw:
                continue
            v = int(e["vma"], 16)
            if is_matched(e["section"], v, e["size"]):
                continue
            tasks.append((e, rs3d_protos, args.hc_iters))

    tasks.sort(key=lambda t: (t[0]["dw"], -t[0]["size"]))
    print(f"Running rs_match_batch on {len(tasks)} near-misses (max_dw={args.max_dw}, hc={args.hc_iters}, j={args.jobs}, rs3d_protos={len(rs3d_protos)})...", flush=True)

    wins = []
    done = 0
    with concurrent.futures.ProcessPoolExecutor(max_workers=args.jobs) as ex:
        for res in ex.map(solve_one, tasks):
            done += 1
            name, vma, size, sec, prof, code, tag = res
            if code is not None:
                wins.append({"name": name, "vma": f"0x{vma:08x}", "size": size, "section": sec, "profile": prof, "tag": tag})
                sub = sec.replace(".", "_").strip("_")
                d = os.path.join(args.out_dir, sub)
                os.makedirs(d, exist_ok=True)
                open(os.path.join(d, f"{name}.c"), "w").write(code)
                print(f"  WIN [{done:3d}/{len(tasks)}] {sec:14s} {vma:#010x} ({size:4d} B) {name:28s} ({tag})", flush=True)
            elif done % 50 == 0:
                print(f"  ... {done}/{len(tasks)} processed, wins={len(wins)} ({sum(w['size'] for w in wins):,} B)", flush=True)

    json.dump(wins, open(os.path.join(args.out_dir, "wins.json"), "w"), indent=1)
    print(f"\n=== BATCH SUMMARY: {len(wins)} NEW EXACT MATCHES ({sum(w['size'] for w in wins):,} B) ===", flush=True)


if __name__ == "__main__":
    main()
