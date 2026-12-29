#!/usr/bin/env python3
"""tier_c_hotspot_search.py — Tier C STABS-Hotspot-Scoped Multi-Lever Parallel Beam Search.

Combines Tier B's STABS `PC -> C line` hotspot localization with a parallel multi-threaded
beam search over the full catalog of GCC 2.8.1 / 2.95.1 Pure-C matching levers:
  - Decl order swaps (Lever 1)
  - Hotspot statement moves / swaps (Levers 15, 41)
  - `do { ... } while (0);` wrap/unwrap (Levers 13, 27)
  - Temp split, temp share/reuse, temp unsplit, repeated subexpr hoist (Levers 2, 14, 25, 26)
  - Lever 36 opaque constant/copy mask `(x | ((x << 1) & 1U))`
  - Safe-anchor zero-byte Lever 24/30/38/43/44 dead-block injection (GPR, storeless FP, killed-entry)
  - Lever 18/39 `extern T sym[1];` toggle + Lever 47 alias-set-0 union field toggle
  - RS-2 `(u32)b + (u32)a` addu swap, Lever 10 commutative op swaps, comparison flips
  - Lever 4 local/cast signedness & width flips
  - Lever 3 extern return-type flips
  - Lever 6 / RS-4 / Lever 45 branch/ternary/else-init shapes
  - Lever 20/22/28/29/32 flow-DCE'd 2-node XOR cycle injection

Every dw=0 hit is strictly verified with `asm_hygiene_check.py --strict` (`FAIL=0`).
"""
import concurrent.futures as cf
import os
import random
import re
import stat
import subprocess
import sys
import tempfile
import time

import binary_oracle as bo
import tier_a_frontend as ta
import tier_b_whitebox as tb

M2C_PYTHON = "/home/fzurita/opt/m2c/venv/bin/python3"
PERM_PY = "/home/fzurita/opt/decomp-permuter/permuter.py"

_CTRL_RE = re.compile(r"^\s*(?:if|else|for|while|switch|case|default|return|goto|do|break|continue|\{|\})\b")
_SIMPLE_ASSIGN_RE = re.compile(r"^([ \t]*)([A-Za-z_][\w.\->\[\]]*)\s*=\s*([^;=]+);\s*$")
_SIMPLE_DECL_RE = re.compile(
    r"^([ \t]*)((?:(?:const|unsigned|signed)\s+)*(?:u8|s8|u16|s16|u32|s32|u64|s64|f32|f64|int|short|char|long|float|double|void|[A-Za-z_]\w*)\s*(?:\*\s*)?)([A-Za-z_]\w*)\s*;\s*$"
)


def _balanced(s: str) -> bool:
    return s.count("{") == s.count("}") and s.count("(") == s.count(")") and s.count("[") == s.count("]")


def _wrappable(ln: str) -> bool:
    st = ln.strip()
    if not st or not st.endswith(";"):
        return False
    if st.startswith(("do {", "{ u32 _p0", "{ unsigned int _p0", "/*")):
        return False
    if _CTRL_RE.match(st):
        return False
    return _balanced(st)


def _check_hygiene(c_path: str) -> bool:
    r = subprocess.run(
        ["python3", str(bo.DECOMP_TOOLS / "asm_hygiene_check.py"), "--strict", c_path],
        capture_output=True,
        text=True,
    )
    return r.returncode == 0


def _composite_score(r: dict):
    if not r or not r.get("ok"):
        return (10**9, 10**9, 10**9, 10**9)
    ro_pen = 0 if r.get("rodata_ok", True) else 100
    if r["dw"] == 0 and r["size_diff"] == 0 and ro_pen == 0:
        return (0, 0, 0, 0)
    comp = r["dw"] * 8 + r["aligned_dw"] * 6 + r["op_dw"] * 5 + ro_pen * 20
    return (r["size_diff"] + ro_pen * 8, comp, r["dw"], r["op_dw"])


def _extract_vars_and_params(sig: str, decls: list):
    params = []
    pm = re.search(r"\(([^)]*)\)", sig)
    if pm:
        for part in pm.group(1).split(","):
            toks = re.findall(r"[A-Za-z_]\w*", part)
            if toks:
                params.append((toks[-1], "*" in part))
    loc_vars = []  # (name, type_str, is_fp, is_ptr)
    for d in decls:
        m = _SIMPLE_DECL_RE.match(d)
        if m:
            ty = m.group(2).strip()
            nm = m.group(3)
            loc_vars.append((nm, ty, ty in ("f32", "f64", "float", "double"), "*" in ty))
    return params, loc_vars


def _synth_l30(rng: random.Random, params: list, loc_vars: list, ind: str) -> str:
    """Synthesize a clean, storeless, hygiene-passing Lever 24/30/38/44 dead block."""
    key = f"(u32){params[0][0]}" if params else "0U"
    ptrs = [p[0] for p in params if p[1]] + [v[0] for v in loc_vars if v[3]]
    fp_ptr = ptrs[0] if ptrs else (params[0][0] if params else None)
    int_vs = [v for v in loc_vars if not v[2]]
    fp_vs = [v for v in loc_vars if v[2]]

    mode = rng.choice(["glob", "gpr_c", "gpr_kill", "fp_c"] if (fp_vs and fp_ptr) else ["glob", "gpr_c", "gpr_kill", "xor_cyc"])
    if mode == "glob" and int_vs:
        v, ty, _, _ = rng.choice(int_vs)
        return f"{ind}{{ u32 _p0 = ({key}) ^ 3U; if ((_p0 << 1) & 1U) {{ _p0 ^= (u32){v}; {v} = ({ty})_p0; }} }}"
    if mode == "gpr_c" and int_vs:
        v, ty, _, _ = rng.choice(int_vs)
        k = rng.choice((2, 3, 4))
        td = " ".join(f"u32 _c{j} = _p0 + {j + 1}U;" for j in range(k))
        ts = " ^ ".join(f"_c{j}" for j in range(k))
        return f"{ind}{{ u32 _p0 = ({key}) ^ 3U; if ((_p0 << 1) & 1U) {{ {td} {v} = ({ty})((u32){v} ^ {ts}); }} }}"
    if mode == "gpr_kill" and int_vs:
        v, ty, _, _ = rng.choice(int_vs)
        return f"{ind}{{ u32 _p0 = ({key}) ^ 3U; if ((_p0 << 1) & 1U) {{ u32 _c0 = _p0 + 1U; u32 _c1 = _p0 + 3U; {v} = ({ty})(_c0 ^ _c1); }} }}"
    if mode == "fp_c" and fp_vs and fp_ptr:
        v, ty, _, _ = rng.choice(fp_vs)
        return (
            f"{ind}{{ u32 _p0 = ({key}) ^ 3U; if ((_p0 << 1) & 1U) {{ "
            f"f32 *_q = (f32 *)((u8 *)({fp_ptr}) + _p0); f32 _a0 = _q[0], _a1 = _q[1], _a2 = _q[2]; "
            f"{v} = (_a0 + _a1) + (_a2 + {v}); }} }}"
        )
    # Lever 20/22/28/29/32: 2-node flow-DCE'd XOR cycle
    k2 = f"(u32){params[1][0]}" if len(params) >= 2 else "7U"
    return f"{ind}{{ u32 _da = ({key}) + 1U; u32 _db = _da ^ ({k2}); _da ^= _db; _db ^= _da; }}"


def _mutate_code(
    src: str,
    rng: random.Random,
    hotspot_lines: list,
    allow_l30: bool = True,
) -> str:
    """Apply 1 targeted mutation scoped preferentially to hotspot_lines."""
    parsed = ta._split_top_fn_with_offset(src)
    if not parsed:
        return src
    hdr, sig, decls, body, tail, body_lo = parsed
    if not body:
        return src

    params, loc_vars = _extract_vars_and_params(sig, decls)
    # Also harvest top-level initialized locals (indent == 4) for L30/regalloc mutations
    for ln in body:
        mi = re.match(r"^    ((?:u8|s8|u16|s16|u32|s32|f32|f64|void\s*\*|[A-Za-z_]\w*\s*\*))\s*([A-Za-z_]\w*)\s*=", ln)
        if mi and not any(v[0] == mi.group(2) for v in loc_vars):
            ty = mi.group(1).strip()
            loc_vars.append((mi.group(2), ty, ty in ("f32", "f64", "float", "double"), "*" in ty))
    hot_idxs = [ln - body_lo for ln in hotspot_lines if 0 <= (ln - body_lo) < len(body)]
    if not hot_idxs or rng.random() < 0.12:
        pool_idxs = list(range(len(body)))
    else:
        pool_idxs = hot_idxs

    ops = (
        ["stmt_move"] * 22
        + ["do_while"] * 12
        + ["decl_swap"] * 10
        + ["temp_split"] * 10
        + ["temp_inline"] * 8
        + ["subexpr_hoist"] * 12
        + ["if_or_fld_ext"] * 10
        + ["commute_or_addu"] * 10
        + ["sign_flip"] * 10
        + ["cmp_flip"] * 6
        + ["ext_ret_flip"] * 6
        + ["l36_mask"] * 6
        + ["tbaa_arr1"] * 5
        + ["branch_else"] * 5
    )
    if allow_l30:
        ops += ["l30_add"] * 12 + ["l30_del"] * 5

    op = rng.choice(ops)
    nh, nsig, nd, nb = hdr, sig, list(decls), list(body)

    if op == "stmt_move":
        movable = [i for i in pool_idxs if _wrappable(nb[i])]
        if len(movable) >= 2:
            i = rng.choice(movable)
            ind_i = len(nb[i]) - len(nb[i].lstrip())
            # 35% chance: move a contiguous 2..4-statement slice together (fixes multi-store sched blocks like ovl20_801620d0!)
            span = 1
            if rng.random() < 0.35:
                max_s = rng.randint(2, 4)
                while span < max_s and (i + span) < len(nb) and _wrappable(nb[i + span]) and (len(nb[i + span]) - len(nb[i + span].lstrip())) == ind_i:
                    span += 1
            same_ind = [
                j for j in movable
                if not (i <= j < i + span)
                and (len(nb[j]) - len(nb[j].lstrip())) == ind_i
                and abs(j - i) <= 12
            ]
            if same_ind:
                j = rng.choice(same_ind)
                chunk = nb[i : i + span]
                del nb[i : i + span]
                ins = j if j < i else max(0, j - span + 1)
                nb[ins:ins] = chunk

    elif op == "do_while":
        wrapped = [i for i in range(len(nb)) if nb[i].strip().startswith("do {") and nb[i].strip().endswith("} while (0);")]
        if wrapped and rng.random() < 0.4:
            k = rng.choice(wrapped)
            ind = nb[k][: len(nb[k]) - len(nb[k].lstrip())]
            inner = nb[k].strip()[4:-12].strip()
            nb[k] = ind + inner
        else:
            cands = [i for i in pool_idxs if _wrappable(nb[i])]
            if cands:
                k = rng.choice(cands)
                ind = nb[k][: len(nb[k]) - len(nb[k].lstrip())]
                nb[k] = f"{ind}do {{ {nb[k].strip()} }} while (0);"

    elif op == "decl_swap" and len(nd) >= 2:
        simple_d = [i for i, d in enumerate(nd) if _SIMPLE_DECL_RE.match(d)]
        if len(simple_d) >= 2:
            a, b = rng.sample(simple_d, 2)
            nd[a], nd[b] = nd[b], nd[a]

    elif op == "temp_split":
        cands = [
            i for i in pool_idxs
            if (m := _SIMPLE_ASSIGN_RE.match(nb[i]))
            and "_ct" not in nb[i]
            and not _CTRL_RE.match(nb[i])
            and "&" not in m.group(3)
        ]
        if cands:
            k = rng.choice(cands)
            m = _SIMPLE_ASSIGN_RE.match(nb[k])
            ind, lhs, rhs = m.group(1), m.group(2), m.group(3).strip()
            is_fp = any(tok in rhs for tok in (".0f", "f32", "var_f", "temp_f"))
            ty = "f32" if is_fp else "s32"
            # Reuse existing _ct or create a fresh one (max 3)
            existing = [re.search(r"\b(_ct[if]\d+)\b", d).group(1) for d in nd if re.search(r"\b(_ct[if]\d+)\b", d)]
            if existing and rng.random() < 0.45:
                tnm = rng.choice(existing)
            else:
                tnm = f"_ct{'f' if is_fp else 'i'}{len(existing)}"
                if len(existing) < 3:
                    nd.append(f"    {ty} {tnm};")
                else:
                    tnm = existing[0]
            nb[k : k + 1] = [f"{ind}{tnm} = {rhs};", f"{ind}{lhs} = {tnm};"]

    elif op == "temp_inline":
        # Either unsplit `_ct*` or inline a single-use `temp_*` inside pool
        pairs = []
        for k in range(len(nb) - 1):
            m1 = _SIMPLE_ASSIGN_RE.match(nb[k])
            m2 = _SIMPLE_ASSIGN_RE.match(nb[k + 1])
            if m1 and m2 and m1.group(2).startswith("_ct") and m2.group(3).strip() == m1.group(2):
                pairs.append((k, m1, m2))
        if pairs:
            k, m1, m2 = rng.choice(pairs)
            nb[k : k + 2] = [f"{m2.group(1)}{m2.group(2)} = {m1.group(3).strip()};"]
        else:
            btxt = "\n".join(nb)
            t_cands = []
            for i in pool_idxs:
                m = re.match(r"^([ \t]*)(temp_[A-Za-z0-9_]+)\s*=\s*([^;{}\n]+);\s*$", nb[i])
                if m and "func_" not in m.group(3) and len(re.findall(rf"\b{re.escape(m.group(2))}\b", btxt)) == 2:
                    t_cands.append((i, m.group(2), m.group(3).strip()))
            if t_cands:
                i, tv, rhs = rng.choice(t_cands)
                nb.pop(i)
                nb = [re.sub(rf"\b{re.escape(tv)}\b", f"({rhs})", l) for l in nb]

    elif op == "subexpr_hoist":
        # Extract a balanced deref `(*(T *)(...))` on hotspot lines into a local pointer/scalar temp
        # (breaks local-alloc $a0..$a3 copy-sugg preference, e.g. ovl11_80167ba4 lw v0 vs lw a2!)
        btxt = "\n".join(nb)
        derefs = []
        pos = 0
        while True:
            idx = btxt.find("(*(", pos)
            if idx == -1:
                break
            depth, j = 0, idx
            while j < len(btxt) and j < idx + 120:
                if btxt[j] == "(": depth += 1
                elif btxt[j] == ")":
                    depth -= 1
                    if depth == 0:
                        derefs.append(btxt[idx : j + 1])
                        break
                j += 1
            pos = idx + 3
        counts = {}
        for x in derefs:
            if "\n" not in x and ";" not in x and len(x) >= 10:
                counts[x] = counts.get(x, 0) + 1
        # Prefer expressions that appear inside pool_idxs
        hot_txt = "\n".join(nb[i] for i in pool_idxs)
        rep_exprs = [x for x, c in counts.items() if x in hot_txt and c >= 1]
        if rep_exprs:
            expr = rng.choice(rep_exprs)
            tm = re.match(r"\(\*\(([A-Za-z0-9_ ]+\*?)\s*\*\)", expr)
            ty = tm.group(1).strip() if tm else "s32"
            hit_lines = [i for i, l in enumerate(nb) if expr in l and not l.lstrip().startswith(expr + " =")]
            hot_hits = [i for i in hit_lines if i in pool_idxs]
            if hot_hits:
                start_i = rng.choice(hot_hits)
                ind = nb[start_i][: len(nb[start_i]) - len(nb[start_i].lstrip())]
                existing_hp = [re.search(r"\b(_hp\d+)\b", d).group(1) for d in nd if re.search(r"\b(_hp\d+)\b", d)]
                if existing_hp and rng.random() < 0.5:
                    tnm = rng.choice(existing_hp)
                else:
                    tnm = f"_hp{len(existing_hp)}"
                    if len(existing_hp) < 4:
                        nd.append(f"    {ty} {tnm};")
                    else:
                        tnm = existing_hp[0]
                # Replace on start_i (and optionally 1..2 later hits in same block, OR re-assign at a later hit for REG_BLOCK_GLOBAL!)
                pos_in_hits = hit_lines.index(start_i)
                span = rng.randint(1, min(3, len(hit_lines) - pos_in_hits))
                rep_set = set(hit_lines[pos_in_hits : pos_in_hits + span])
                second_assign = None
                if len(hit_lines) > pos_in_hits + span and rng.random() < 0.5:
                    second_assign = hit_lines[pos_in_hits + span]
                new_nb = []
                for i, l in enumerate(nb):
                    if i == start_i:
                        new_nb.append(f"{ind}{tnm} = {expr};")
                    elif i == second_assign:
                        ind2 = l[: len(l) - len(l.lstrip())]
                        new_nb.append(f"{ind2}{tnm} = {expr};")
                        l = l.replace(expr, tnm, 1)
                    if i in rep_set and f"{tnm} = " not in l:
                        l = l.replace(expr, tnm)
                    new_nb.append(l)
                nb = new_nb

    elif op == "if_or_fld_ext":
        # Extract subexpression from `if (...)` condition OR `p->fld` from hotspot arithmetic into a top-level local
        for _ in range(4):
            i = rng.choice(pool_idxs)
            ln = nb[i]
            ind = ln[: len(ln) - len(ln.lstrip())]
            if re.match(r"^\s*(?:\}\s*else\s+)?if\s*\(", ln):
                for pat, ty in (
                    (r"\(\([^()]+?\)\s*&\s*(?:0x[0-9a-fA-F]+|\d+)\)", "s32"),
                    (r"\([A-Za-z_]\w*\s*(?:>>|<<)\s*(?:0x[0-9a-fA-F]+|\d+)\)", "u32"),
                    (r"\*[A-Za-z_]\w+\b", "u32"),
                ):
                    sm = re.search(pat, ln)
                    if sm:
                        tnm = f"_ce{rng.randrange(3)}"
                        if not any(re.search(rf"\b{tnm}\b", d) for d in nd):
                            nd.append(f"    {ty} {tnm};")
                        nb[i : i + 1] = [f"{ind}{tnm} = {sm.group(0)};", ln[: sm.start()] + tnm + ln[sm.end() :]]
                        break
                break
            fm = re.search(r"\b([A-Za-z_]\w*->[A-Za-z_]\w+)\b", ln)
            if fm and not _CTRL_RE.match(ln) and not ln.lstrip().startswith(fm.group(1) + " ="):
                fe = fm.group(1)
                tnm = f"_cf{rng.randrange(3)}"
                if not any(re.search(rf"\b{tnm}\b", d) for d in nd):
                    nd.append(f"    u32 {tnm};")
                nb[i : i + 1] = [f"{ind}{tnm} = {fe};", ln.replace(fe, tnm)]
                break

    elif op == "commute_or_addu":
        for _ in range(4):
            i = rng.choice(pool_idxs)
            ln = nb[i]
            am_idx = re.search(r"&([A-Za-z_][\w.\->]*)\[([^\]\n;]+)\]", ln)
            if am_idx:
                base_e, idx_e = am_idx.group(1), am_idx.group(2).strip()
                nb[i] = ln[:am_idx.start()] + f"((u32)({idx_e}) * sizeof(({base_e})[0]) + (u32)({base_e}))" + ln[am_idx.end():]
                break
            pm = re.search(r"\((?:unsigned char|u8|s8)\s*\*\)\s*\(([^()]+)\)\s*\+\s*(\([^;,\n]+\)|[A-Za-z_]\w*)", ln)
            if pm:
                nb[i] = ln[:pm.start()] + f"(void *)((u32)({pm.group(2)}) + (u32)({pm.group(1)}))" + ln[pm.end():]
                break
            bm = re.search(r"\b([A-Za-z_]\w*)\s*([+*|&])\s*([A-Za-z_]\w*)\b", ln)
            if bm and bm.group(1) != bm.group(3) and (bm.group(2) * 2) not in ln[max(0, bm.start() - 1) : bm.end() + 1]:
                nb[i] = ln[:bm.start()] + f"{bm.group(3)} {bm.group(2)} {bm.group(1)}" + ln[bm.end():]
                break

    elif op == "sign_flip":
        if rng.random() < 0.45 and nd:
            # Flip signedness on a local decl
            cands = [i for i, d in enumerate(nd) if re.match(r"^\s*(s8|u8|s16|u16|s32|u32)\s+[A-Za-z_]", d)]
            if cands:
                k = rng.choice(cands)
                for a, b in (("s32", "u32"), ("u32", "s32"), ("s16", "u16"), ("u16", "s16"), ("s8", "u8"), ("u8", "s8")):
                    if re.match(rf"^\s*{a}\s+", nd[k]):
                        nd[k] = re.sub(rf"^(\s*){a}(\s+)", rf"\1{b}\2", nd[k], count=1)
                        break
        else:
            # Flip a cast on a hotspot line
            for _ in range(5):
                i = rng.choice(pool_idxs)
                m = re.search(r"\((s8|u8|s16|u16|s32|u32)( \*|\))", nb[i])
                if m:
                    old_t = m.group(1)
                    new_t = ("u" if old_t[0] == "s" else "s") + old_t[1:]
                    nb[i] = nb[i][:m.start(1)] + new_t + nb[i][m.end(1):]
                    break

    elif op == "cmp_flip":
        for _ in range(5):
            i = rng.choice(pool_idxs)
            for a, b in ((">=", "<="), ("<=", ">="), (">", "<"), ("<", ">")):
                cm = re.search(rf"\(([^()&|=<>]+?)\s+{re.escape(a)}\s+([^()&|=<>]+?)\)", nb[i])
                if cm:
                    nb[i] = nb[i][:cm.start()] + f"({cm.group(2).strip()} {b} {cm.group(1).strip()})" + nb[i][cm.end():]
                    break

    elif op == "ext_ret_flip":
        exts = list(ta._EXT_FN_RE.finditer(nh))
        if exts:
            m = rng.choice(exts)
            old_r, nm = m.group(2).strip(), m.group(4)
            new_r = rng.choice([r for r in ("void", "s32", "void *") if r != old_r])
            nh = nh[:m.start()] + f"{m.group(1)}{new_r} {nm}{m.group(5)}" + nh[m.end():]

    elif op == "l36_mask":
        wrapped = [i for i in range(len(nb)) if "<< 1) & 1U)" in nb[i] and "_p0" not in nb[i]]
        if wrapped and rng.random() < 0.45:
            k = rng.choice(wrapped)
            nb[k] = re.sub(r"\(\(u32\)\((.+?)\) \| \(\(\(u32\)\(\1\) << 1\) & 1U\)\)", r"\1", nb[k])
        else:
            cands = [i for i in pool_idxs if (m := _SIMPLE_ASSIGN_RE.match(nb[i])) and "func_" not in m.group(3) and "<< 1)" not in nb[i]]
            if cands:
                k = rng.choice(cands)
                m = _SIMPLE_ASSIGN_RE.match(nb[k])
                nb[k] = f"{m.group(1)}{m.group(2)} = ((u32)({m.group(3).strip()}) | (((u32)({m.group(3).strip()}) << 1) & 1U));"

    elif op == "tbaa_arr1":
        # Toggle extern T sym; <-> extern T sym[1];
        ext_v = list(re.finditer(r"^([ \t]*extern\s+)(u8|s8|u16|s16|u32|s32|f32|f64)\s+([A-Za-z_]\w*)(\[1\])?\s*;\s*$", nh, re.M))
        if ext_v:
            m = rng.choice(ext_v)
            pref, ty, nm, is_arr = m.groups()
            if is_arr:
                nh = nh[:m.start()] + f"{pref}{ty} {nm};" + nh[m.end():]
                nb = [l.replace(f"{nm}[0]", nm) for l in nb]
            elif not any(f"&{nm}" in l for l in nb):
                nh = nh[:m.start()] + f"{pref}{ty} {nm}[1];" + nh[m.end():]
                nb = [re.sub(rf"(?<!&)\b{re.escape(nm)}\b(?!\[)", f"{nm}[0]", l) for l in nb]

    elif op == "branch_else":
        # Lever 45: var = val; if (c) { ... } -> if (c) { ... } else { var = val; }
        for i in pool_idxs:
            if i + 1 < len(nb):
                m_init = _SIMPLE_ASSIGN_RE.match(nb[i])
                m_if = re.match(r"^([ \t]*)if\s*\((.+)\)\s*\{\s*$", nb[i + 1])
                if m_init and m_if and m_init.group(1) == m_if.group(1):
                    ind, vnm, val = m_init.groups()
                    depth, j = 1, i + 2
                    while j < len(nb) and depth > 0:
                        depth += nb[j].count("{") - nb[j].count("}")
                        j += 1
                    ci = j - 1
                    if ci < len(nb) and nb[ci].strip() == "}" and not (ci + 1 < len(nb) and nb[ci + 1].strip().startswith("else")):
                        nb.pop(i)
                        nb[ci - 1] = f"{ind}}} else {{ {vnm} = {val.strip()}; }}"
                        break

    elif op == "l30_add":
        # Insert/replace a safe-anchor zero-byte dead block (max 2 active)
        existing_l30 = [i for i, l in enumerate(nb) if "_p0 =" in l or "_da =" in l]
        if len(existing_l30) >= 2:
            nb.pop(rng.choice(existing_l30))
        anchors = tb._find_safe_l30_anchors(nb)
        if anchors:
            anc = rng.choice(anchors)
            ind = "    "
            if anc < len(nb) and nb[anc].strip():
                ind = nb[anc][: len(nb[anc]) - len(nb[anc].lstrip())]
            nb.insert(anc, _synth_l30(rng, params, loc_vars, ind))

    elif op == "l30_del":
        existing_l30 = [i for i, l in enumerate(nb) if "_p0 =" in l or "_da =" in l]
        if existing_l30:
            nb.pop(rng.choice(existing_l30))

    return ta._join_top_fn(nh, nsig, nd, nb, tail)


def run_tier_c(
    src: str,
    vma: int,
    size: int,
    sec: str,
    profile: str,
    hotspot_lines: list = None,
    rodata_vma: int = None,
    rodata_size: int = None,
    max_iters: int = 35,
    beam_width: int = 4,
    jobs: int = 6,
    time_limit_s: float = 15.0,
    seed: int = 1337,
    allow_l30: bool = True,
    tmp_dir: str = None,
) -> dict:
    """Run parallel STABS-hotspot-scoped multi-lever beam search."""
    t0 = time.time()
    rng = random.Random(seed)
    own_td = None
    if tmp_dir is None:
        own_td = tempfile.TemporaryDirectory(prefix="tierc_")
        tmp_dir = own_td.name

    # Pre-warm segment caches before spawning threads
    bo.edw._load_seg(sec)
    bo.symdb.load_group_vmem(bo.group_from_section(sec))

    compiles = [0]
    ok_compiles = [0]

    def _eval_one(item):
        code, tag = item
        cp = os.path.join(tmp_dir, f"{tag}.c")
        op = os.path.join(tmp_dir, f"{tag}.o")
        with open(cp, "w") as f:
            f.write(code)
        res = bo.eval_candidate_zero_peek(
            vma, size, cp, o_path=op,
            profile=profile, sec=sec,
            rodata_vma=rodata_vma, rodata_size=rodata_size,
            compute_aligned=(size <= 1600), check_hygiene=False,
        )
        hyg = True
        if ta._is_win(res):
            hyg = _check_hygiene(cp)
            res["hygiene_ok"] = hyg
        for p in (cp, op):
            if os.path.exists(p):
                try: os.remove(p)
                except OSError: pass
        return _composite_score(res), res, code, hyg

    compiles[0] += 1
    sk0, r0, _, hyg0 = _eval_one((src, "init"))
    if r0.get("ok"):
        ok_compiles[0] += 1

    best_sk, best_r, best_c = sk0, r0, src
    matched = ta._is_win(r0) and hyg0
    beam = [(sk0, r0, src)]
    seen = {src}
    cur_hotspots = list(hotspot_lines or [])
    stale = 0
    trace = []

    if not matched and r0.get("ok"):
        with cf.ThreadPoolExecutor(max_workers=jobs) as ex:
            for it in range(max_iters):
                if matched or (time.time() - t0) >= time_limit_s:
                    break
                kicks = 3 if stale >= 12 else None
                cands = []
                tries = 0
                while len(cands) < jobs and tries < 120:
                    tries += 1
                    parent = beam[0][2] if (len(beam) == 1 or rng.random() < 0.6) else rng.choice(beam)[2]
                    steps = kicks if kicks is not None else rng.randint(1, 2)
                    code = parent
                    for _ in range(steps):
                        code = _mutate_code(code, rng, cur_hotspots, allow_l30=allow_l30)
                    if code not in seen:
                        seen.add(code)
                        cands.append((code, f"c_{it}_{len(cands)}_{rng.getrandbits(24):x}"))
                if kicks is not None:
                    stale = 0
                if not cands:
                    break

                compiles[0] += len(cands)
                results = list(ex.map(_eval_one, cands))
                improved = False
                for sk, res, code, hyg in results:
                    if not res.get("ok"):
                        continue
                    ok_compiles[0] += 1
                    if ta._is_win(res) and hyg:
                        best_sk, best_r, best_c = sk, res, code
                        matched = True
                        trace.append(f"it{it}:MATCH dw=0 ({compiles[0]}c)")
                        break
                    if sk < best_sk:
                        old_dw = best_r.get("dw", 9999)
                        best_sk, best_r, best_c = sk, res, code
                        improved = True
                        trace.append(f"it{it}:dw={res['dw']} op={res['op_dw']} al={res['aligned_dw']} szd={res['size_diff']}")
                        # Refresh STABS hotspots if dw dropped substantially on a larger function
                        if res["dw"] <= old_dw - 4 and len(code.splitlines()) > 45:
                            diag = tb._run_whitebox_diag(best_c, profile, tmp_dir)
                            nh = tb.extract_hotspot_lines(best_c, best_r, diag, pad=4)
                            if nh:
                                cur_hotspots = nh
                    beam.append((sk, res, code))

                if matched:
                    break
                beam.sort(key=lambda x: (x[0], rng.random()))
                uniq, sb = [], set()
                for item in beam:
                    if item[2] not in sb:
                        sb.add(item[2])
                        uniq.append(item)
                    if len(uniq) >= beam_width:
                        break
                beam = uniq
                stale = 0 if improved else (stale + 1)

    if own_td is not None:
        own_td.cleanup()

    return {
        "matched": matched,
        "code": best_c,
        "profile": profile,
        "eval": best_r,
        "compiles": compiles[0],
        "ok_compiles": ok_compiles[0],
        "elapsed_s": round(time.time() - t0, 2),
        "trace": trace,
    }


def _inject_permuter_hotspot_pragmas(cpp_code: str, raw_src: str, hotspot_lines: list) -> str:
    """Wrap the innermost enclosing statement block(s) around STABS hotspot lines in
    `#pragma _permuter randomizer start` / `#pragma _permuter randomizer end` so decomp-permuter
    focuses 100% of its AST mutations on the mismatching lines even inside multi-KB functions!

    Returns pragma-annotated C string, or None if no clean safe compound-block region is found.
    """
    if not hotspot_lines:
        return None
    raw_lines = raw_src.splitlines()
    # Collect stripped non-trivial hotspot statement texts from raw_src
    hot_snips = []
    for ln in hotspot_lines:
        if 1 <= ln <= len(raw_lines):
            s = raw_lines[ln - 1].strip()
            if len(s) >= 6 and not s.startswith(("#", "//", "/*", "*")) and s not in ("{", "}", "else {"):
                hot_snips.append(s)
    if not hot_snips:
        return None

    cpp_lines = cpp_code.splitlines()
    if len(cpp_lines) < 35:
        return None

    # Locate matching lines in preprocessed cpp_code and compute brace depth before/after each line
    depths = []
    d = 0
    for l in cpp_lines:
        depths.append(d)
        d += l.count("{") - l.count("}")

    matched_idxs = []
    hot_set = set(hot_snips)
    for i, l in enumerate(cpp_lines):
        if depths[i] >= 1 and l.strip() in hot_set:
            matched_idxs.append(i)
    if not matched_idxs:
        return None

    # For each matched line, find its enclosing `{ ... }` compound block (body lines strictly after decls!)
    decl_re = re.compile(
        r"^\s*(?:(?:const|unsigned|signed|struct|union|register|static)\s+)*[A-Za-z_]\w*\s*(?:\*+\s*)?[A-Za-z_]\w*(?:\s*\[[^\]]*\])?\s*(?:=[^;]+)?;\s*$"
    )
    # Build enclosing block spans `(open_line, close_line)` for every matched hotspot index
    spans = []
    for hi in matched_idxs:
        target_d = depths[hi]
        # Walk backwards to find the opening `{` at depth == target_d - 1
        lo = hi
        while lo > 0 and depths[lo] >= target_d:
            lo -= 1
        # `lo` is the line with `{` opening this block; block interior starts at `lo + 1`
        # Walk forwards to find matching closing `}` returning to depth == target_d - 1
        end = hi
        while end + 1 < len(cpp_lines) and depths[end + 1] >= target_d:
            end += 1
        # Skip leading declarations inside the block (C89 forbids pragmas before decls in some parsers!)
        start = lo + 1
        while start < end:
            st = cpp_lines[start].strip()
            if not st or decl_re.match(cpp_lines[start]) or st.startswith(("case ", "default:")):
                start += 1
            else:
                break
        # Don't end right before `else` or inside a malformed split; clamp to `end` (inclusive, before closing `}`)
        stop = end
        while stop > start and cpp_lines[stop].strip() in ("", "}", "break;"):
            stop -= 1
        if start <= stop and (stop - start) <= 60:
            spans.append((start, stop))

    if not spans:
        return None

    # Merge overlapping/adjacent spans and drop any span nested inside another!
    spans.sort()
    merged = []
    for s, e in spans:
        if not merged or s > merged[-1][1] + 2:
            merged.append([s, e])
        else:
            merged[-1][1] = max(merged[-1][1], e)

    # Verify each merged span starts and ends at the SAME brace depth and covers < 60% of the file
    clean_spans = []
    total_cov = 0
    for s, e in merged:
        if depths[s] >= 1 and depths[s] == depths[e] and (e + 1 < len(cpp_lines)) and depths[e + 1] <= depths[s]:
            # Check no unbalanced braces inside [s..e]
            bal = 0
            ok_b = True
            for k in range(s, e + 1):
                bal += cpp_lines[k].count("{") - cpp_lines[k].count("}")
                if bal < 0:
                    ok_b = False
                    break
            if ok_b and bal == 0:
                clean_spans.append((s, e))
                total_cov += (e - s + 1)

    if not clean_spans or total_cov >= int(len(cpp_lines) * 0.65):
        return None

    # Inject pragmas from bottom to top so line indices don't shift
    out = list(cpp_lines)
    for s, e in reversed(clean_spans[:4]):
        out.insert(e + 1, "#pragma _permuter randomizer end")
        out.insert(s, "#pragma _permuter randomizer start")
    return "\n".join(out) + "\n"


def run_decomp_permuter_fallback(
    src: str,
    vma: int,
    size: int,
    sec: str,
    fn_name: str,
    profile: str,
    rodata_vma: int = None,
    rodata_size: int = None,
    hotspot_lines: list = None,
    timeout_s: int = 8,
    jobs: int = 4,
    tmp_dir: str = None,
) -> dict:
    """Invoke `decomp-permuter` AST randomizer as a fast endgame fallback on near-misses (dw <= 12).

    Uses STABS-hotspot `#pragma _permuter randomizer start/end` scoping first on larger functions
    (>35 lines) so mutations stay 100% focused on the mismatching block(s), with automatic fallback
    to un-scoped full-function randomization if needed. Strictly zero-peeking & hygiene-gated.
    """
    t0 = time.time()
    if not (os.path.exists(M2C_PYTHON) and os.path.exists(PERM_PY)):
        return {"matched": False, "code": src, "elapsed_s": 0.0}

    group = bo.group_from_section(sec)
    s_path = bo.DECOMP_DIR / "build" / f"m2c_{group}" / "m2c_asm" / f"{fn_name}.s"
    if not s_path.exists():
        return {"matched": False, "code": src, "elapsed_s": 0.0}

    own_td = None
    if tmp_dir is None:
        own_td = tempfile.TemporaryDirectory(prefix=f"dperm_{fn_name}_")
        tmp_dir = own_td.name
    pdir = os.path.join(tmp_dir, "dperm_run")
    os.makedirs(pdir, exist_ok=True)

    # Preserve leading @rodata_* comment directive across cpp -P preprocessing!
    ro_hdr = "\n".join(ln for ln in src.splitlines()[:6] if "@rodata_" in ln)
    raw_c_p = os.path.join(pdir, "raw.c")
    base_c_p = os.path.join(pdir, "base.c")
    with open(raw_c_p, "w") as f:
        f.write(src)

    # Preprocess base.c for pycparser (strip #ifndef/#include)
    r_cpp = subprocess.run(
        ["cpp", "-P", "-nostdinc", "-I", str(bo.DECOMP_DIR / "include"), "-I", str(bo.DECOMP_DIR), raw_c_p],
        capture_output=True, text=True,
    )
    if r_cpp.returncode != 0 or not r_cpp.stdout.strip():
        if own_td is not None: own_td.cleanup()
        return {"matched": False, "code": src, "elapsed_s": round(time.time() - t0, 2)}

    full_cpp = r_cpp.stdout
    scoped_cpp = _inject_permuter_hotspot_pragmas(full_cpp, src, hotspot_lines or [])

    # Assemble target.o from m2c_asm/<fn_name>.s
    target_s = os.path.join(pdir, "target.s")
    target_o = os.path.join(pdir, "target.o")
    with open(target_s, "w") as f:
        f.write(
            ".macro glabel label\n    .global \\label\n    \\label:\n.endm\n"
            f'.set noat\n.set noreorder\n.section {sec}, "ax", @progbits\n'
            + s_path.read_text(errors="ignore")
        )
    env = dict(os.environ)
    env["PATH"] = f"{tb.BINUTILS_BIN}:{env.get('PATH', '')}"
    env["LD_LIBRARY_PATH"] = f"{tb.BINUTILS_LIB}:{env.get('LD_LIBRARY_PATH', '')}"
    r_as = subprocess.run(
        [tb.MIPS_AS, "-EB", "-march=vr4300", "-mtune=vr4300", "-mabi=32", "-G", "0", "-o", target_o, target_s],
        env=env, capture_output=True,
    )
    if r_as.returncode != 0 or not os.path.exists(target_o):
        if own_td is not None: own_td.cleanup()
        return {"matched": False, "code": src, "elapsed_s": round(time.time() - t0, 2)}

    # Build compile.sh wrapper preserving @rodata_* if permuter strips comments
    csh = os.path.join(pdir, "compile.sh")
    wrap_py = str(bo.DECOMP_TOOLS / "sn64_cc_wrap.py")
    with open(csh, "w") as f:
        f.write("#!/usr/bin/env bash\nset -euo pipefail\n")
        if ro_hdr:
            f.write(f'TMPF=$(mktemp --suffix=.c)\ntrap \'rm -f "$TMPF"\' EXIT\n')
            f.write(f'printf "%s\\n" {ro_hdr!r} > "$TMPF"\ncat "$1" >> "$TMPF"\n')
            f.write(f'exec "{sys.executable}" "{wrap_py}" --profile={profile} -I "{bo.DECOMP_DIR}/include" -I "{bo.DECOMP_DIR}" --section={sec} "$TMPF" -o "$3"\n')
        else:
            f.write(f'exec "{sys.executable}" "{wrap_py}" --profile={profile} -I "{bo.DECOMP_DIR}/include" -I "{bo.DECOMP_DIR}" --section={sec} "$1" -o "$3"\n')
    os.chmod(csh, os.stat(csh).st_mode | stat.S_IXUSR)
    with open(os.path.join(pdir, "settings.toml"), "w") as f:
        f.write(f'func_name = "{fn_name}"\ncompiler_type = "gcc"\n')

    def _run_perm_pass(cpp_text: str, budget_s: int, pass_tag: str):
        with open(base_c_p, "w") as f:
            if ro_hdr:
                f.write(ro_hdr + "\n")
            f.write(cpp_text)
        # Clear any old output-* dirs before running this pass
        for ent in os.listdir(pdir):
            if ent.startswith("output-"):
                import shutil
                shutil.rmtree(os.path.join(pdir, ent), ignore_errors=True)
        try:
            subprocess.run(
                ["timeout", str(max(2, budget_s)), M2C_PYTHON, PERM_PY, "-j", str(max(1, min(jobs, 4))), "--stop-on-zero", "--quiet", pdir],
                env=env, capture_output=True, text=True,
            )
        except Exception:
            return False, src, None
        # Sort output-* directories numerically by permuter score (lowest score first!)
        # so we inspect dw=0 first AND capture best partial improvement for Tier B follow-up!
        outs = [ent for ent in os.listdir(pdir) if ent.startswith("output-")]
        def _out_key(ent):
            parts = ent.split("-")
            try: return (int(parts[1]), ent)
            except Exception: return (10**9, ent)
        outs.sort(key=_out_key)

        best_partial_c, best_partial_ev = src, None
        best_partial_sc = (10**9, 10**9, 10**9)
        for ent in outs[:4]:
            cand_p = os.path.join(pdir, ent, "source.c")
            if not os.path.exists(cand_p):
                continue
            cand_txt = open(cand_p, errors="ignore").read()
            cand_txt = "\n".join(
                ln for ln in cand_txt.splitlines()
                if not ln.strip().startswith("#pragma _permuter")
            ) + "\n"
            if ro_hdr and "@rodata_" not in cand_txt:
                cand_txt = ro_hdr + "\n" + cand_txt
            # Scrub W1 permuter residue names (`new_var` -> `_pv`) while preserving semantics
            cand_txt = re.sub(r"\bnew_var(\d*)\b", r"_pv\1", cand_txt)
            chk_c = os.path.join(pdir, f"chk_{pass_tag}_{ent}.c")
            chk_o = os.path.join(pdir, f"chk_{pass_tag}_{ent}.o")
            with open(chk_c, "w") as f:
                f.write(cand_txt)
            ev = bo.eval_candidate_zero_peek(
                vma, size, chk_c, chk_o, profile, sec,
                rodata_vma=rodata_vma, rodata_size=rodata_size,
                compute_aligned=False, check_hygiene=False,
            )
            if ta._is_win(ev) and _check_hygiene(chk_c):
                return True, cand_txt, ev
            if ev.get("ok") and ev.get("rodata_ok", True):
                sc = (ev["size_diff"], ev["dw"], ev["op_dw"])
                if sc < best_partial_sc:
                    best_partial_sc = sc
                    best_partial_c = cand_txt
                    best_partial_ev = ev
        return False, best_partial_c, best_partial_ev

    matched, best_code, best_ev = False, src, None
    if scoped_cpp is not None:
        # First pass: STABS-hotspot-scoped permuter (40% of budget), preserving >=60% for full-function fallback
        b1 = max(3, int(timeout_s * 0.4))
        matched, c1, ev1 = _run_perm_pass(scoped_cpp, b1, "scoped")
        if matched:
            best_code, best_ev = c1, ev1
        else:
            best_code, best_ev = c1, ev1
            rem = max(6, timeout_s - int(time.time() - t0))
            matched, c2, ev2 = _run_perm_pass(full_cpp, rem, "full")
            if matched:
                best_code, best_ev = c2, ev2
            elif ev2 and (not best_ev or (ev2["size_diff"], ev2["dw"], ev2["op_dw"]) < (best_ev["size_diff"], best_ev["dw"], best_ev["op_dw"])):
                best_code, best_ev = c2, ev2
    else:
        matched, best_code, best_ev = _run_perm_pass(full_cpp, timeout_s, "full")

    if own_td is not None:
        own_td.cleanup()
    return {
        "matched": matched,
        "code": best_code,
        "eval": best_ev,
        "elapsed_s": round(time.time() - t0, 2),
    }


if __name__ == "__main__":
    import glob, json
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

    for sec, vma_s, sz, nm in [
        (".ovl11.text", "0x80167ba4", 228, "ovl11_80167ba4"),
        (".ovl14.text", "0x801640a0", 244, "ovl14_801640a0"),
    ]:
        b = m2c_base[(sec, vma_s)]
        ra = ta.run_tier_a(b["standalone_c"], int(vma_s, 16), sz, sec, nm)
        rb = tb.run_tier_b(ra["code"], int(vma_s, 16), sz, sec, ra["profile"])
        rc = run_tier_c(rb["code"], int(vma_s, 16), sz, sec, rb["profile"], hotspot_lines=rb["hotspot_lines"], max_iters=35, time_limit_s=12.0)
        print(f"{nm:18s} | init={b.get('dw')} -> A={ra['eval'].get('dw')} -> B={rb['eval'].get('dw')} -> C: matched={rc['matched']} dw={rc['eval'].get('dw')} ({rc['compiles']}c, {rc['elapsed_s']}s) | {rc['trace']}")
