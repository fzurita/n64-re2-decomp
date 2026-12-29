#!/usr/bin/env python3
"""tier_b_whitebox.py — Tier B White-Box GCC 2.8.1/2.95.1 RTL & STABS Analytical Solver.

Compiles the current candidate with `-g -dl -dg -dS`, extracts exact compiler internals:
  - PC (byte offset) -> C source line mapping via STABS (`objdump -d -l`)
  - Exact C variable -> allocated hard register mapping via `.stabs` + `.lreg`/`.greg`
  - Exact `.lreg` per-pseudo `(refs, live_len, pri, block, calls, hard_reg)`
  - Exact `REG_N_SETS` counts (detecting `sched1`'s `0x7f000001` single-def priority boost)

Then closes the loop by emitting targeted, analytical C rewrites (zero blind search):
  B1. Exact regalloc priority / tie-break solver (Levers 1, 13, 15)
  B2. `sched1` `0x7f000001` single-def (`REG_N_SETS == 1`) toggle (Levers 26, 42)
  B3. TBAA / `MEM_IN_STRUCT_P` selective barrier solver (Levers 18, 39, 41, 47)
  B4. `.greg`-targeted zero-byte Lever 30 conflict & `REG_BLOCK_GLOBAL` synthesizer (Levers 24, 30, 43, 44)
  B5. Hotspot-targeted `addu` commute, signedness, Lever 36 opaque mask & chained assign (RS-2, L4, L10, L25, L36, L37)
  B6. `reorg.c` branch-likely & return-shape patcher (Levers 6, 33, 45)
"""
import math
import os
import pathlib
import re
import subprocess
import tempfile
from collections import Counter, defaultdict

import binary_oracle as bo
import sn64_cc_wrap as scw
import tier_a_frontend as ta

BINUTILS_BIN = bo.REPO_ROOT / ".toolchain" / "binutils" / "usr" / "bin"
BINUTILS_LIB = bo.REPO_ROOT / ".toolchain" / "binutils" / "usr" / "lib" / "x86_64-linux-gnu"
MIPS_AS = str(BINUTILS_BIN / "mips-linux-gnu-as")
MIPS_OBJDUMP = str(BINUTILS_BIN / "mips-linux-gnu-objdump")


def _cc1_path_for_profile(profile: str):
    p = scw.PROFILES.get(profile, {})
    cc_kind = p.get("cc", "gcc281")
    tc = bo.REPO_ROOT / ".toolchain"
    if cc_kind == "gcc281":
        return str(tc / "gcc2.8.1pm" / "cc1"), p.get("cc_flags", ["-O2", "-mips2", "-msplit-addresses"])
    if cc_kind == "kmc":
        return str(tc / "kmc" / "cc1"), p.get("cc_flags", ["-O2", "-mips2"])
    if cc_kind in ("gcc295", "gcc2951_w32", "gcc295_w32"):
        return str(tc / "gcc2951_w32" / "cc1"), p.get("cc_flags", ["-O2", "-mips2"])
    return str(tc / "gcc2.8.1pm" / "cc1"), ["-O2", "-mips2", "-msplit-addresses"]


def _floor_log2(n: int) -> int:
    if n <= 1:
        return 0
    return int(math.floor(math.log2(n)))


def _gcc_pri(refs: int, live_len: int) -> int:
    if live_len <= 0:
        live_len = 1
    if refs <= 0:
        return 0
    return (_floor_log2(refs) * refs * 10000) // live_len


def _run_whitebox_diag(src: str, profile: str, tmp_dir: str) -> dict:
    """Compile src with `-g -dl -dg -dS` and extract PC->line, var->hard_reg, .lreg, .greg."""
    c_path = os.path.join(tmp_dir, "wb.c")
    i_path = os.path.join(tmp_dir, "wb.i")
    s_path = os.path.join(tmp_dir, "wb.s")
    o_path = os.path.join(tmp_dir, "wb.o")
    with open(c_path, "w") as f:
        f.write(src)

    # Preprocess keeping # line markers (no -P!)
    inc_args = ["-I", str(bo.DECOMP_DIR / "include"), "-I", str(bo.DECOMP_DIR)]
    r_cpp = subprocess.run(["cpp", "-nostdinc"] + inc_args + [c_path, i_path], capture_output=True, text=True)
    if r_cpp.returncode != 0:
        return {"ok": False, "error": r_cpp.stderr}

    cc1_bin, cc_flags = _cc1_path_for_profile(profile)
    # Strip any flags unsupported by direct cc1
    clean_flags = [fl for fl in cc_flags if not fl.startswith(("-I", "-D"))]
    cmd = [cc1_bin, "-quiet", "-G", "0"] + clean_flags + ["-g", "-dl", "-dg", "-dS", i_path, "-o", s_path]
    r_cc1 = subprocess.run(cmd, cwd=tmp_dir, capture_output=True, text=True)
    if r_cc1.returncode != 0 or not os.path.exists(s_path):
        return {"ok": False, "error": r_cc1.stderr}

    # Assemble to .o with binutils gas for exact PC -> C-line mapping via objdump -d -l
    env = dict(os.environ)
    env["LD_LIBRARY_PATH"] = f"{BINUTILS_LIB}:{env.get('LD_LIBRARY_PATH', '')}"
    r_as = subprocess.run([MIPS_AS, "-EB", "-mips2", "-G", "0", "-O0", "-o", o_path, s_path], env=env, capture_output=True, text=True)

    pc_to_line = {}
    if r_as.returncode == 0 and os.path.exists(o_path):
        r_od = subprocess.run([MIPS_OBJDUMP, "-d", "-l", o_path], env=env, capture_output=True, text=True)
        cur_line = None
        for ln in r_od.stdout.splitlines():
            ml = re.match(r"^.*wb\.c:(\d+)\s*$", ln)
            if ml:
                cur_line = int(ml.group(1))
                continue
            mp = re.match(r"^\s*([0-9a-fA-F]+):\s+[0-9a-fA-F]{8}\s+", ln)
            if mp and cur_line is not None:
                pc_to_line[int(mp.group(1), 16)] = cur_line

    # Parse `.stabs` variable -> hard_reg mapping from wb.s
    # Register var: .stabs "var_v0:r(0,1)",64,0,18,2  (type 64 = N_RSYM, last num = hard regno!)
    # Param in reg: .stabs "arg0:P(0,25)",64,0,16,16
    var_to_hreg = {}
    hreg_to_vars = defaultdict(list)
    s_txt = open(s_path, errors="ignore").read()
    for m in re.finditer(r'\.stabs\s+"([A-Za-z_]\w*):[rP]\([^"]*\)",64,0,(\d+),(\d+)', s_txt):
        vnm, dline, hreg = m.group(1), int(m.group(2)), int(m.group(3))
        var_to_hreg[vnm] = hreg
        if vnm not in hreg_to_vars[hreg]:
            hreg_to_vars[hreg].append(vnm)

    # Parse .lreg pseudo stats + hard reg assignments + REG_N_SETS
    lreg_path = i_path + ".lreg"
    pseudos = {}  # regno -> dict
    hard_to_pseudos = defaultdict(list)
    reg_n_sets = Counter()
    if os.path.exists(lreg_path):
        lt = open(lreg_path, errors="ignore").read()
        for m in re.finditer(
            r"^Register (\d+) used (\d+) times across (\d+) insns in block (-?\d+);(?: crosses (\d+) calls;)?",
            lt,
            re.M,
        ):
            rno, refs, llen, bb = int(m.group(1)), int(m.group(2)), int(m.group(3)), int(m.group(4))
            calls = int(m.group(5)) if m.group(5) else 0
            pseudos[rno] = {
                "reg": rno, "refs": refs, "len": llen, "bb": bb,
                "calls": calls, "pri": _gcc_pri(refs, llen), "hreg": None,
            }
        for m in re.finditer(r"^;; Register (\d+) in (\d+)\.", lt, re.M):
            rno, hreg = int(m.group(1)), int(m.group(2))
            if rno in pseudos:
                pseudos[rno]["hreg"] = hreg
            hard_to_pseudos[hreg].append(rno)
        # Count (set (reg... N) ...) for REG_N_SETS
        for m in re.finditer(r"\(set \(reg(?:/[a-z]+)?:\w+ (\d+)\)", lt):
            reg_n_sets[int(m.group(1))] += 1

    # Parse .greg final dispositions + hard regs used
    greg_path = i_path + ".greg"
    hard_regs_used = set()
    if os.path.exists(greg_path):
        gt = open(greg_path, errors="ignore").read()
        for m in re.finditer(r"(\d+)\s+in\s+(\d+)", gt.split(";; Hard regs used:")[0]):
            rno, hreg = int(m.group(1)), int(m.group(2))
            if rno in pseudos:
                pseudos[rno]["hreg"] = hreg
            if rno not in hard_to_pseudos[hreg]:
                hard_to_pseudos[hreg].append(rno)
        mh = re.search(r";; Hard regs used:\s*([0-9 ]+)", gt)
        if mh:
            hard_regs_used = {int(x) for x in mh.group(1).split() if x.isdigit()}

    for rno, info in pseudos.items():
        info["n_sets"] = reg_n_sets.get(rno, 0)

    return {
        "ok": True,
        "pc_to_line": pc_to_line,
        "var_to_hreg": var_to_hreg,
        "hreg_to_vars": dict(hreg_to_vars),
        "pseudos": pseudos,
        "hard_to_pseudos": dict(hard_to_pseudos),
        "hard_regs_used": hard_regs_used,
    }


def _split_fn_containing_line(src: str, target_line_1idx: int):
    """Split the top-level C function (including `static __inline__` helpers!) containing `target_line_1idx`.
    Returns `(hdr, sig, decls, body, tail, body_lo_1idx)` or None.
    """
    lines = src.splitlines()
    brace_depth = 0
    cand_idxs = []
    for i, ln in enumerate(lines):
        s = ln.strip()
        if brace_depth == 0 and s and not s.startswith(("typedef ", "extern ", "#", "/*", "//", "*", "struct ", "union ", "enum ")):
            if "(" in s and "{" in s and not s.startswith((" ", "\t")):
                cand_idxs.append(i)
            elif "(" in s and ")" in s and not s.endswith(";") and i + 1 < len(lines) and lines[i + 1].strip() == "{":
                cand_idxs.append(i + 1)
        brace_depth += ln.count("{") - ln.count("}")

    decl_re = re.compile(
        r"^\s*(?:(?:const|unsigned|signed|struct|union|register)\s+)*[A-Za-z_]\w*"
        r"(?:\s*(?:\*+\s*)?[A-Za-z_]\w*(?:\s*\[[^\]]*\])?(?:\s*,\s*(?:\*+\s*)?[A-Za-z_]\w*(?:\s*\[[^\]]*\])?)*"
        r"|\s*\(\s*\*\s*[A-Za-z_]\w*\s*\)\s*\([^;\n]*\))\s*;\s*$"
    )
    for fn_idx in cand_idxs:
        depth = 0
        close_idx = -1
        for i in range(fn_idx, len(lines)):
            depth += lines[i].count("{") - lines[i].count("}")
            if depth <= 0 and "}" in lines[i]:
                close_idx = i
                break
        if close_idx <= fn_idx:
            continue
        if (fn_idx + 1) <= target_line_1idx <= (close_idx + 1):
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
                body_start + 1,
            )
    return None


def extract_hotspot_lines(src: str, eval_res: dict, diag: dict, pad: int = 3, include_inlines: bool = False) -> list:
    """Return sorted 1-indexed C line numbers corresponding to mismatching PCs (padded by ±pad)."""
    lines = src.splitlines()
    nlines = len(lines)
    if not diag.get("ok") or not diag.get("pc_to_line"):
        return []
    pc_map = diag["pc_to_line"]
    raw_lines = set()
    for widx in eval_res.get("diffs", []):
        pc = widx * 4
        if pc in pc_map:
            raw_lines.add(pc_map[pc])
        else:
            # Find nearest preceding PC
            prev_pcs = [p for p in pc_map if p <= pc]
            if prev_pcs:
                raw_lines.add(pc_map[max(prev_pcs)])

    if include_inlines:
        expanded = set()
        for ln in raw_lines:
            for d in range(-pad, pad + 1):
                x = ln + d
                if 1 <= x <= nlines:
                    expanded.add(x)
        return sorted(expanded)

    # Clamp to function body using exact 1-indexed body_line_start
    parsed = ta._split_top_fn_with_offset(src)
    if not parsed:
        return sorted(raw_lines)
    hdr, sig, decls, body, tail, body_lo = parsed
    body_hi = body_lo + len(body) - 1

    expanded = set()
    for ln in raw_lines:
        for d in range(-pad, pad + 1):
            x = ln + d
            if body_lo <= x <= body_hi and 1 <= x <= nlines:
                expanded.add(x)
    return sorted(expanded)


# ---------------------------------------------------------------------------
# Analytical Rule B1: Exact Regalloc Priority & Tie-Break Solver (Levers 1, 13, 15)
# ---------------------------------------------------------------------------
def _rule_b1_regalloc_pri(src: str, diff_info: dict, diag: dict, hotspot_lines: list, parsed_override: tuple = None) -> list:
    parsed = parsed_override or ta._split_top_fn_with_offset(src)
    if not parsed:
        return []
    hdr, sig, decls, body, tail, body_lo = parsed
    cands = []

    reg_swaps = diff_info.get("reg_swaps", [])
    if not reg_swaps and not diff_info.get("sched_swap_pairs") and diff_info.get("dw", 99) > 12:
        return []

    hreg_to_vars = diag.get("hreg_to_vars", {})
    pseudos = diag.get("pseudos", {})
    h2p = diag.get("hard_to_pseudos", {})

    # Collect C variable names involved in swapped hard registers
    involved_vars = []
    for (cand_hr, ref_hr), _cnt in reg_swaps[:6]:
        for hr in (cand_hr, ref_hr):
            for v in hreg_to_vars.get(hr, []):
                if v not in involved_vars:
                    involved_vars.append(v)

    # 1) Lever 1: Exact declaration-order swap for involved locals + stack-slot decl swaps (`spXX`/`_stk_pad`)
    decl_var_idx = {}
    for idx, d in enumerate(decls):
        m = re.search(r"\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;\s*$", d)
        if m:
            decl_var_idx[m.group(1)] = idx

    stk_idxs = [i for i, d in enumerate(decls) if re.search(r"\b(?:sp[0-9A-Fa-f]+|_stk_pad|_stk_[0-9A-Fa-f]+)\b", d)]
    if len(stk_idxs) >= 2:
        for k in range(len(stk_idxs)):
            for m in range(k + 1, len(stk_idxs)):
                ia, ib = stk_idxs[k], stk_idxs[m]
                nd = list(decls)
                nd[ia], nd[ib] = nd[ib], nd[ia]
                cands.append((f"B1_stkswap_{ia}_{ib}", ta._join_top_fn(hdr, sig, nd, body, tail)))

    for i, va in enumerate(involved_vars):
        for vb in involved_vars[i + 1 :]:
            if va in decl_var_idx and vb in decl_var_idx:
                ia, ib = decl_var_idx[va], decl_var_idx[vb]
                nd = list(decls)
                nd[ia], nd[ib] = nd[ib], nd[ia]
                cands.append((f"B1_declswap_{va}_{vb}", ta._join_top_fn(hdr, sig, nd, body, tail)))
    # Move each involved local to top of declarations
    for va in involved_vars[:6]:
        if va in decl_var_idx and decl_var_idx[va] > 0:
            ia = decl_var_idx[va]
            nd = [decls[ia]] + decls[:ia] + decls[ia + 1 :]
            cands.append((f"B1_decltop_{va}", ta._join_top_fn(hdr, sig, nd, body, tail)))

    # 2) Lever 13: Analytical `do { ... } while (0);` priority boost on hotspot lines or involved vars
    hot_body_idxs = [ln - body_lo for ln in hotspot_lines if 0 <= (ln - body_lo) < len(body)]
    if not hot_body_idxs:
        hot_body_idxs = list(range(min(len(body), 30)))

    # Compute exact required nesting depth k for pairs where pri(B) < pri(A)
    target_depths = [1, 2]
    for (cand_hr, ref_hr), _ in reg_swaps[:3]:
        pa = h2p.get(cand_hr, [])
        pb = h2p.get(ref_hr, [])
        if pa and pb and pa[0] in pseudos and pb[0] in pseudos:
            p_a, p_b = pseudos[pa[0]], pseudos[pb[0]]
            if p_b["pri"] <= p_a["pri"]:
                for k in range(1, 5):
                    if _gcc_pri(p_b["refs"] + k, p_b["len"]) > p_a["pri"]:
                        if k not in target_depths:
                            target_depths.append(k)
                        break

    ctrl_re = re.compile(r"^\s*(?:if|else|for|while|switch|case|default|return|goto|do|break|continue|\{|\})\b")
    wrappable = [
        i for i in hot_body_idxs
        if body[i].strip().endswith(";")
        and not ctrl_re.match(body[i])
        and body[i].count("{") == body[i].count("}")
        and body[i].count("(") == body[i].count(")")
    ]
    for bi in wrappable[:10]:
        st = body[bi].strip()
        ind = body[bi][: len(body[bi]) - len(body[bi].lstrip())]
        for depth in target_depths[:3]:
            wrapped = st
            for _ in range(depth):
                wrapped = f"do {{ {wrapped} }} while (0);"
            nb = list(body)
            nb[bi] = ind + wrapped
            cands.append((f"B1_L13_d{depth}_L{bi}", ta._join_top_fn(hdr, sig, decls, nb, tail)))

    # 2b) Loop-latch `do { ... } while (0);` Lever 13 (boosts loop IV refs even when diff PC is elsewhere in loop, fixes func_8005bc04!)
    for bi in range(len(body) - 1):
        st = body[bi].strip()
        nxt = body[bi + 1].strip()
        if (
            nxt.startswith(("} while", "}"))
            and st.endswith(";")
            and not st.startswith(("do {", "return", "break", "continue", "goto", "if", "else"))
            and re.search(r"(\+\+|--|\+=|-=)", st)
            and body[bi].count("{") == body[bi].count("}")
        ):
            ind = body[bi][: len(body[bi]) - len(body[bi].lstrip())]
            for depth in (1, 2):
                wrapped = st
                for _ in range(depth):
                    wrapped = f"do {{ {wrapped} }} while (0);"
                nb = list(body)
                nb[bi] = ind + wrapped
                cands.append((f"B1_L13_latch_d{depth}_L{bi}", ta._join_top_fn(hdr, sig, decls, nb, tail)))

    # Contiguous slice moves (lengths 2, 3, 4) strictly within hotspot wrappable runs
    # (Prioritized BEFORE pairwise swaps so multi-store sched blocks like ovl20_801620d0 1572B never hit the round cap!)
    wrappable_set = set(wrappable)
    for bi in wrappable[:12]:
        ind_i = len(body[bi]) - len(body[bi].lstrip())
        for span in (2, 3, 4):
            if bi + span > len(body):
                break
            if not all((bi + k) in wrappable_set and (len(body[bi + k]) - len(body[bi + k].lstrip())) == ind_i for k in range(span)):
                break
            for target_off in (-5, -4, -3, -2, -1, span + 1, span + 2, span + 3, span + 4):
                bj = bi + target_off
                if 0 <= bj <= len(body) - span and bj != bi:
                    ref_idx = min(bj, len(body) - 1)
                    if ref_idx in wrappable_set and (len(body[ref_idx]) - len(body[ref_idx].lstrip())) == ind_i:
                        nb = list(body)
                        chunk = nb[bi : bi + span]
                        del nb[bi : bi + span]
                        ins = bj if bj < bi else max(0, bj - span)
                        nb[ins:ins] = chunk
                        cands.append((f"B1_slice{span}_{bi}_to_{ins}", ta._join_top_fn(hdr, sig, decls, nb, tail)))

    # 3) Lever 15: Move an independent assignment (or in-place pairwise swap) across the hotspot window
    for bi in wrappable[:14]:
        ind_i = len(body[bi]) - len(body[bi].lstrip())
        for delta in (-4, -3, -2, -1, 1, 2, 3, 4):
            bj = bi + delta
            if 0 <= bj < len(body) and bj in wrappable and (len(body[bj]) - len(body[bj].lstrip())) == ind_i:
                nb = list(body)
                nb.insert(bj, nb.pop(bi))
                cands.append((f"B1_L15_mv_{bi}_{bj}", ta._join_top_fn(hdr, sig, decls, nb, tail)))
        # In-place pairwise swap (stmt[bi] <-> stmt[bj]) for 2 <= bj - bi <= 4 (distinct from move!)
        for delta in (2, 3, 4):
            bj = bi + delta
            if bj < len(body) and bj in wrappable and (len(body[bj]) - len(body[bj].lstrip())) == ind_i:
                nb = list(body)
                nb[bi], nb[bj] = nb[bj], nb[bi]
                cands.append((f"B1_swap_{bi}_{bj}", ta._join_top_fn(hdr, sig, decls, nb, tail)))

    return cands


# ---------------------------------------------------------------------------
# Analytical Rule B2: sched1 0x7f000001 Single-Def (REG_N_SETS == 1) Toggle (Levers 26, 42)
# ---------------------------------------------------------------------------
def _rule_b2_reg_n_sets(src: str, diff_info: dict, diag: dict, hotspot_lines: list) -> list:
    if not diff_info.get("sched_swap_pairs") and diff_info.get("op_dw", 0) == 0:
        return []
    parsed = ta._split_top_fn_with_offset(src)
    if not parsed:
        return []
    hdr, sig, decls, body, tail, body_lo = parsed
    hot_body_idxs = [ln - body_lo for ln in hotspot_lines if 0 <= (ln - body_lo) < len(body)]

    # Find simple `var = rhs;` assignments on hotspot lines and split/reuse temps
    cands = []
    assign_re = re.compile(r"^([ \t]*)([A-Za-z_]\w*)\s*=\s*([^;{}\n]+);\s*$")
    loc_types = {}
    for d in decls:
        m = re.match(r"^\s*(s32|u32|s16|u16|s8|u8|f32)\s+([A-Za-z_]\w*)\s*;\s*$", d)
        if m:
            loc_types[m.group(2)] = m.group(1)

    body_txt = "\n".join(body)
    for bi in hot_body_idxs[:10]:
        m = assign_re.match(body[bi])
        if not m:
            continue
        ind, lhs, rhs = m.groups()
        # If lhs is assigned only once (REG_N_SETS == 1), try reusing another dead/prior temp of same type
        n_assigns = len(re.findall(rf"(?<![.\->])\b{re.escape(lhs)}\s*=(?!=)", body_txt))
        if n_assigns == 1 and lhs in loc_types:
            ty = loc_types[lhs]
            # Split into a fresh temp (gives rhs REG_N_SETS=1) or add a dead self-reuse inside a Lever 30 guard
            same_t = [v for v, t in loc_types.items() if t == ty and v != lhs]
            for other in same_t[:2]:
                # Only safe if other is not live across lhs's range (compiler verifies via exact_dw!)
                nb = [re.sub(rf"\b{re.escape(lhs)}\b", other, l) if i >= bi else l for i, l in enumerate(body)]
                cands.append((f"B2_reuse_{lhs}_as_{other}", ta._join_top_fn(hdr, sig, decls, nb, tail)))
        elif n_assigns >= 2 and lhs in loc_types:
            # Inverse: split second def into a fresh temp so it gets REG_N_SETS == 1 (`0x7f000001`)!
            t_new = f"_b2_{lhs}"
            nd = decls + [f"    {loc_types[lhs]} {t_new};"]
            nb = [re.sub(rf"\b{re.escape(lhs)}\b", t_new, l) if i >= bi else l for i, l in enumerate(body)]
            cands.append((f"B2_split_{lhs}_L{bi}", ta._join_top_fn(hdr, sig, nd, nb, tail)))

    # B2b: Lever 26 block-to-function-scope variable hoisting (`{ s32 ox, oz; ... }` -> top-level `s32 ox, oz;`)
    for bi in hot_body_idxs[:12]:
        ln = body[bi]
        mh = re.match(r"^([ \t]{8,})(u8|s8|u16|s16|u32|s32|f32|f64|[A-Za-z_]\w*\s*\*)\s*([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)\s*;\s*$", ln)
        if mh:
            ty_h, vars_h = mh.group(2).strip(), mh.group(3).strip()
            vnames = [v.strip() for v in vars_h.split(",")]
            if not any(re.search(rf"\b{re.escape(v)}\b", "\n".join(decls)) for v in vnames):
                nd = [f"    {ty_h} {vars_h};"] + decls
                nb = body[:bi] + body[bi + 1 :]
                cands.append((f"B2_hoist_decl_L{bi}", ta._join_top_fn(hdr, sig, nd, nb, tail)))
    return cands


# ---------------------------------------------------------------------------
# Analytical Rule B3: TBAA / MEM_IN_STRUCT_P Selective Barrier Solver (Levers 18, 39, 41, 47)
# ---------------------------------------------------------------------------
def _rule_b3_tbaa(src: str, diff_info: dict, hotspot_lines: list) -> list:
    parsed = ta._split_top_fn_with_offset(src)
    if not parsed:
        return []
    hdr, sig, decls, body, tail, body_lo = parsed
    body_txt = "\n".join(body)
    cands = []

    # 1) Lever 18 / 39: Toggle `extern T sym;` <-> `extern T sym[1];` (scalars AND structs!)
    for m in list(re.finditer(r"^([ \t]*extern\s+)(u8|s8|u16|s16|u32|s32|f32|f64|void\s*\*)\s+([A-Za-z_]\w*)\s*;\s*$", hdr, re.M))[:8]:
        pref, ty, nm = m.groups()
        if re.search(rf"\b{re.escape(nm)}\b", body_txt) and not re.search(rf"&\s*{re.escape(nm)}\b", body_txt):
            nh = hdr[:m.start()] + f"{pref}{ty} {nm}[1];" + hdr[m.end():]
            nb = [re.sub(rf"(?<!&)\b{re.escape(nm)}\b(?!\[)", f"{nm}[0]", l) for l in body]
            cands.append((f"B3_L18_arr1_{nm}", ta._join_top_fn(nh, sig, decls, nb, tail)))
    # Also toggle `extern StructType D_...;` <-> `extern StructType D_...[1];` (`&D_...` -> `D_...`, fixes func_800609e0!)
    for m in list(re.finditer(r"^([ \t]*extern\s+)([A-Z][A-Za-z0-9_]*)\s+([A-Za-z_]\w*)\s*;\s*$", hdr, re.M))[:6]:
        pref, ty, nm = m.groups()
        if re.search(rf"&\s*{re.escape(nm)}\b", body_txt):
            nh = hdr[:m.start()] + f"{pref}{ty} {nm}[1];" + hdr[m.end():]
            nb = [re.sub(rf"&\s*\b{re.escape(nm)}\b", nm, l) for l in body]
            cands.append((f"B3_L18_starr1_{nm}", ta._join_top_fn(nh, sig, decls, nb, tail)))

    # 2) Lever 47: Wrap individual struct fields accessed on hotspot lines in alias-set-0 union (`union { T v; u8 _r[N]; }`)
    hot_txt = "\n".join(body[ln - body_lo] for ln in hotspot_lines if 0 <= (ln - body_lo) < len(body))
    hot_fields = set(re.findall(r"(?:->|\.)([A-Za-z_]\w*)", hot_txt))
    for fnm in sorted(hot_fields)[:6]:
        fm = re.search(rf"^([ \t]*)(u16|s16|u32|s32|f32|void\s*\*|[A-Za-z_]\w*\s*\*)\s+{re.escape(fnm)}\s*;\s*$", hdr, re.M)
        if fm:
            ind, ty = fm.group(1), fm.group(2).strip()
            sz = 2 if ty in ("u16", "s16") else 4
            nh = hdr[:fm.start()] + f"{ind}union {{ {ty} v; u8 _r[{sz}]; }} {fnm};" + hdr[fm.end():]
            nb = [re.sub(rf"(->|\.)\b{re.escape(fnm)}\b", rf"\1{fnm}.v", l) for l in body]
            cands.append((f"B3_L47_as0_{fnm}", ta._join_top_fn(nh, sig, decls, nb, tail)))

    return cands


# ---------------------------------------------------------------------------
# Analytical Rule B4: .greg-Targeted Lever 30 Conflict & REG_BLOCK_GLOBAL Synthesizer
# ---------------------------------------------------------------------------
def _find_safe_l30_anchors(body: list, hotspot_body_idxs: list = None) -> list:
    """Find Lever 43 safe anchor positions (after calls, before final return, AND end of enclosing hotspot block)."""
    anchors = []
    # Also include end of enclosing switch case / nested block around hotspot (before `break;` or `}`)
    if hotspot_body_idxs:
        hi = max(hotspot_body_idxs)
        for i in range(hi, min(len(body), hi + 20)):
            s = body[i].strip()
            if s in ("break;", "}") or s.startswith("return "):
                anchors.append(i)
                break
    for i, ln in enumerate(body):
        s = ln.strip()
        if re.search(r"\b(?:func_|ovl\d+_|os[A-Z]|synth)\w*\s*\(", s) and s.endswith(";"):
            anchors.append(i + 1)
        elif s.startswith("return "):
            anchors.append(i)
    anchors.append(len(body))
    seen = set()
    out = []
    for a in reversed(anchors):
        if a not in seen and 0 <= a <= len(body):
            seen.add(a)
            out.append(a)
        if len(out) >= 6:
            break
    return out


def _rule_b4_targeted_l30(src: str, diff_info: dict, diag: dict, hotspot_lines: list = None) -> list:
    """Synthesize zero-byte Lever 24/30/44 dead blocks targeted at the exact swapped variables."""
    reg_swaps = diff_info.get("reg_swaps", [])
    if not reg_swaps:
        return []
    parsed = ta._split_top_fn_with_offset(src)
    if not parsed:
        return []
    hdr, sig, decls, body, tail, body_lo = parsed
    body_txt = "\n".join(body)

    # Identify a live pointer/u32 key expression from function parameters
    pm = re.search(r"\(([^)]*)\)", sig)
    param_names = []
    ptr_params = []
    if pm:
        for part in pm.group(1).split(","):
            toks = re.findall(r"[A-Za-z_]\w*", part)
            if toks:
                pnm = toks[-1]
                param_names.append(pnm)
                if "*" in part:
                    ptr_params.append(pnm)
    key_expr = f"(u32){param_names[0]}" if param_names else "0U"
    fp_ptr = ptr_params[0] if ptr_params else (param_names[0] if param_names else None)

    # Identify scalar local variables from BOTH top-level decls AND top-level initialized decls
    loc_types = {}
    for d in decls:
        m = re.match(r"^\s*((?:const\s+)?(?:u8|s8|u16|s16|u32|s32|f32|f64|void\s*\*|[A-Za-z_]\w*\s*\*))\s*([A-Za-z_]\w*)\s*;\s*$", d)
        if m:
            loc_types[m.group(2)] = m.group(1).strip()
    # Also scan top-level (indent == 4 spaces) initialized declarations in body
    for ln in body:
        m = re.match(r"^    ((?:u8|s8|u16|s16|u32|s32|f32|f64|void\s*\*|[A-Za-z_]\w*\s*\*))\s*([A-Za-z_]\w*)\s*=", ln)
        if m and m.group(2) not in ("return", "if", "while", "for"):
            loc_types.setdefault(m.group(2), m.group(1).strip())

    hreg_to_vars = diag.get("hreg_to_vars", {})
    target_vars = []
    fp_swap = False
    for (cand_hr, ref_hr), _ in reg_swaps[:5]:
        if cand_hr >= 32 or ref_hr >= 32:
            fp_swap = True
        for hr in (cand_hr, ref_hr):
            for v in hreg_to_vars.get(hr, []):
                if v in loc_types and v not in target_vars:
                    target_vars.append(v)

    # Fallback: pick locals referenced most in body if stabs missed unnamed/temp vars
    if not target_vars:
        target_vars = [v for v in loc_types if re.search(rf"\b{re.escape(v)}\b", body_txt)][:4]

    hot_b_idxs = [ln - body_lo for ln in (hotspot_lines or []) if 0 <= (ln - body_lo) < len(body)]
    anchors = _find_safe_l30_anchors(body, hot_b_idxs)
    if not anchors or not param_names:
        return []

    cands = []
    # Also emit Lever 20/22/28/29/32 post-block flow-DCE'd 2-node XOR cycle at exit anchors
    k2 = f"(u32){param_names[1]}" if len(param_names) >= 2 else "7U"
    for anc in anchors[:2]:
        ind = "    "
        if anc < len(body) and body[anc].strip():
            ind = body[anc][: len(body[anc]) - len(body[anc].lstrip())]
        xor_blk = f"{ind}{{ u32 _da = ({key_expr}) + 1U; u32 _db = _da ^ ({k2}); _da ^= _db; _db ^= _da; }}"
        nb = list(body)
        nb.insert(anc, xor_blk)
        cands.append((f"B4_L20_xor_a{anc}", ta._join_top_fn(hdr, sig, decls, nb, tail)))
    # Mode 1 (Lever 24 REG_BLOCK_GLOBAL promotion + Mode 2 GPR conflict injection):
    for v in target_vars[:4]:
        vty = loc_types[v]
        is_fp = vty in ("f32", "f64")
        for anc in anchors[:3]:
            ind = "    "
            if anc < len(body) and body[anc].strip():
                ind = body[anc][: len(body[anc]) - len(body[anc].lstrip())]
            if not is_fp:
                # 1a) Pure REG_BLOCK_GLOBAL promotion (Lever 24): touches v inside dead block
                blk_glob = (
                    f"{ind}{{ u32 _p0 = ({key_expr}) ^ 3U; "
                    f"if ((_p0 << 1) & 1U) {{ _p0 ^= (u32){v}; {v} = ({vty})_p0; }} }}"
                )
                nb = list(body)
                nb.insert(anc, blk_glob)
                cands.append((f"B4_L24_glob_{v}_a{anc}", ta._join_top_fn(hdr, sig, decls, nb, tail)))

                # 1b) GPR conflict injection (k = 2, 3, 4 live locals occupying $v0/$v1/$a0/$a1)
                for k in (2, 3, 4):
                    t_decls = " ".join(f"u32 _c{j} = _p0 + {j + 1}U;" for j in range(k))
                    t_sum = " ^ ".join(f"_c{j}" for j in range(k))
                    blk_c = (
                        f"{ind}{{ u32 _p0 = ({key_expr}) ^ 3U; "
                        f"if ((_p0 << 1) & 1U) {{ {t_decls} {v} = ({vty})((u32){v} ^ {t_sum}); }} }}"
                    )
                    nb = list(body)
                    nb.insert(anc, blk_c)
                    cands.append((f"B4_L30_gpr{k}_{v}_a{anc}", ta._join_top_fn(hdr, sig, decls, nb, tail)))

                # 1c) Killed-entry overwrite (Lever 44): overwrites v on entry so v doesn't conflict upstream!
                blk_kill = (
                    f"{ind}{{ u32 _p0 = ({key_expr}) ^ 3U; "
                    f"if ((_p0 << 1) & 1U) {{ u32 _c0 = _p0 + 1U; u32 _c1 = _p0 + 3U; {v} = ({vty})(_c0 ^ _c1); }} }}"
                )
                nb = list(body)
                nb.insert(anc, blk_kill)
                cands.append((f"B4_L44_kill_{v}_a{anc}", ta._join_top_fn(hdr, sig, decls, nb, tail)))
            elif fp_ptr:
                # Storeless FP conflict injection (Lever 38/44)
                blk_fp = (
                    f"{ind}{{ u32 _p0 = ({key_expr}) ^ 3U; "
                    f"if ((_p0 << 1) & 1U) {{ f32 *_q = (f32 *)((u8 *)({fp_ptr}) + _p0); "
                    f"f32 _a0 = _q[0], _a1 = _q[1], _a2 = _q[2]; {v} = (_a0 + _a1) + (_a2 + {v}); }} }}"
                )
                nb = list(body)
                nb.insert(anc, blk_fp)
                cands.append((f"B4_L38_fp_{v}_a{anc}", ta._join_top_fn(hdr, sig, decls, nb, tail)))

    return cands


# ---------------------------------------------------------------------------
# Analytical Rule B5: Hotspot addu Commute, Signedness, L36 Opaque Mask, Chained Assign
# ---------------------------------------------------------------------------
def _extract_balanced_if_cond(line: str):
    """Extract `(cond_inner, start_idx, end_idx)` of `if (cond_inner)` with balanced parens."""
    m = re.search(r"\b(?:if|while)\s*\(", line)
    if not m:
        return None
    i = m.end()
    depth = 1
    while i < len(line) and depth > 0:
        if line[i] == "(": depth += 1
        elif line[i] == ")": depth -= 1
        i += 1
    if depth != 0:
        return None
    return line[m.end() : i - 1], m.end(), i - 1


def _split_top_cmp(cond: str):
    """Split a top-level comparison `LHS op RHS` respecting nested parentheses."""
    depth = 0
    ops = ("<=", ">=", "==", "!=", "<", ">")
    # Bail if logical && or || at top level
    i = 0
    cmp_pos = None
    while i < len(cond):
        ch = cond[i]
        if ch in "([": depth += 1
        elif ch in ")]": depth -= 1
        elif depth == 0:
            if cond[i : i + 2] in ("&&", "||"):
                return None
            if cmp_pos is None:
                for op in ops:
                    if cond[i : i + len(op)] == op:
                        # Avoid matching `->` or `<<` or `>>`
                        if op == ">" and i > 0 and cond[i - 1] in ("-", ">"):
                            continue
                        if op == "<" and i + 1 < len(cond) and cond[i + 1] == "<":
                            continue
                        if op == ">" and i + 1 < len(cond) and cond[i + 1] == ">":
                            continue
                        cmp_pos = (i, op)
                        i += len(op) - 1
                        break
        i += 1
    if not cmp_pos:
        return None
    pos, op = cmp_pos
    return cond[:pos].strip(), op, cond[pos + len(op) :].strip()


def _rule_b5_hotspot_exprs(src: str, diff_info: dict, hotspot_lines: list, parsed_override: tuple = None) -> list:
    parsed = parsed_override or ta._split_top_fn_with_offset(src)
    if not parsed:
        return []
    hdr, sig, decls, body, tail, body_lo = parsed
    hot_idxs = [ln - body_lo for ln in hotspot_lines if 0 <= (ln - body_lo) < len(body)]
    if not hot_idxs:
        hot_idxs = list(range(len(body)))

    cands = []
    # 0a) Subword parameter widening (`s16 argN` -> `s32 argN`, `u16` -> `u32`, `s8`/`u8` -> `s32`)
    #     Fixes prologue `sh $a1, 22($sp)` scheduling on subword params (e.g. func_800609e0 1432B dw=3!)
    if any(ln <= body_lo + 4 for ln in hotspot_lines) or diff_info.get("op_dw", 0) <= 4:
        pm_sig = re.search(r"\(([^)]*)\)", sig)
        if pm_sig:
            pstr = pm_sig.group(1)
            for m_sub in re.finditer(r"\b(s16|u16|s8|u8)\s+([A-Za-z_]\w*)\b", pstr):
                st, pnm = m_sub.groups()
                wide = "u32" if st.startswith("u") else "s32"
                nsig = sig[: pm_sig.start(1) + m_sub.start(1)] + wide + sig[pm_sig.start(1) + m_sub.end(1) :]
                cands.append((f"B5_widen_{pnm}_{wide}", ta._join_top_fn(hdr, nsig, decls, body, tail)))

    # 0b) Comparison-operand commute (`A <= B` <-> `B >= A`, `A < B` <-> `B > A`, `==`, `!=`)
    #     Tries BOTH single hotspot line AND all identical lines across body simultaneously!
    #     (Cracks func_8005ab48 2448B dw=6 op=0 in ONE compile!)
    _CMP_FLIP = {"<=": ">=", ">=": "<=", "<": ">", ">": "<", "==": "==", "!=": "!="}
    seen_cmp_global = set()
    for bi in hot_idxs[:16]:
        ln = body[bi]
        ex = _extract_balanced_if_cond(ln)
        if ex:
            cond_s, c_lo, c_hi = ex
            sp = _split_top_cmp(cond_s)
            if sp:
                lhs_c, op_c, rhs_c = sp
                flipped_cond = f"{rhs_c} {_CMP_FLIP[op_c]} {lhs_c}"
                nln = ln[:c_lo] + flipped_cond + ln[c_hi:]
                nb = list(body)
                nb[bi] = nln
                cands.append((f"B5_cmpflip_L{bi}", ta._join_top_fn(hdr, sig, decls, nb, tail)))
                # If this exact condition appears multiple times in body, also flip ALL occurrences at once!
                if cond_s not in seen_cmp_global and sum(1 for b_l in body if cond_s in b_l) >= 2:
                    seen_cmp_global.add(cond_s)
                    nb_all = [b_l.replace(cond_s, flipped_cond) for b_l in body]
                    cands.append((f"B5_cmpflip_all_L{bi}", ta._join_top_fn(hdr, sig, decls, nb_all, tail)))

    # 1) addu operand swap (RS-2): (u32)(B) + (u32)(A), `&base[idx]`, pointer `+=`, AND commutative a+b / a*b on hotspot lines
    for bi in hot_idxs[:16]:
        ln = body[bi]
        # Pointer `+=` RS-2 commute (`col += arg0;` -> `col = arg0 + col;` / `col = &col[arg0];`
        # and fused prev `col = D_...; col += arg0;` -> `col = arg0 + D_...;` / `&D_...[arg0]`, fixes func_800981d8!)
        m_peq = re.match(r"^([ \t]*)([A-Za-z_]\w*)\s*\+=\s*([^;{}\n]+);\s*$", ln)
        if m_peq:
            ind_p, pv, rhs_p = m_peq.groups()
            rhs_p = rhs_p.strip()
            for tag, repl in (
                ("peq_comm", f"{ind_p}{pv} = ({rhs_p}) + {pv};"),
                ("peq_idx", f"{ind_p}{pv} = &{pv}[{rhs_p}];"),
            ):
                nb = list(body)
                nb[bi] = repl
                cands.append((f"B5_{tag}_L{bi}", ta._join_top_fn(hdr, sig, decls, nb, tail)))
            if bi > 0:
                m_prev = re.match(rf"^([ \t]*)(?:[A-Za-z_]\w*\s*\*\s*)?{re.escape(pv)}\s*=\s*([^;{{}}\n]+);\s*$", body[bi - 1])
                if m_prev and m_prev.group(1) == ind_p:
                    base_prev = m_prev.group(2).strip()
                    decl_pref = body[bi - 1][: body[bi - 1].find("=") + 1]
                    for tag, expr in (
                        ("peq_fuse_comm", f" ({rhs_p}) + ({base_prev});"),
                        ("peq_fuse_idx", f" &({base_prev})[{rhs_p}];"),
                    ):
                        nb = list(body)
                        nb[bi - 1 : bi + 1] = [decl_pref + expr]
                        cands.append((f"B5_{tag}_L{bi}", ta._join_top_fn(hdr, sig, decls, nb, tail)))

        # Indirect function-pointer table callee extraction (`tbl[idx](args);` -> `t = tbl; t[idx](args);`, fixes func_8007bd9c!)
        m_indc = re.match(r"^([ \t]*)([A-Za-z_]\w*)\[([^\]\n]+)\]\s*\(([^;\n]*)\)\s*;\s*$", ln)
        if m_indc:
            ind_c, tbl_nm, idx_c, args_c = m_indc.groups()
            # Try hoisting table pointer via `void ** _ft = (void **)tbl;` OR extracting callee expr via macro-safe local
            m_ext_t = re.search(rf"extern\s+([^;\n]+?)\s+{re.escape(tbl_nm)}\s*\[[^\]]*\]\s*;", hdr)
            if m_ext_t:
                # Extract typedef or function pointer type from `extern void (*tbl[])(args);`
                tline = re.search(rf"^extern\s+([^;\n]*\b{re.escape(tbl_nm)}\b[^;\n]*);\s*$", hdr, re.M)
                if tline:
                    fn_decl = re.sub(rf"\b{re.escape(tbl_nm)}\s*\[[^\]]*\]", "_fn_p", tline.group(1))
                    if "_fn_p" in fn_decl:
                        nb = list(body)
                        nb[bi : bi + 1] = [f"{ind_c}{{ {fn_decl} = {tbl_nm}[{idx_c}]; _fn_p({args_c}); }}"]
                        cands.append((f"B5_callee_ext_L{bi}", ta._join_top_fn(hdr, sig, decls, nb, tail)))
                        nd_f = decls + [f"    {fn_decl};"]
                        nb2 = list(body)
                        nb2[bi : bi + 1] = [f"{ind_c}_fn_p = {tbl_nm}[{idx_c}];", f"{ind_c}_fn_p({args_c});"]
                        cands.append((f"B5_callee_top_L{bi}", ta._join_top_fn(hdr, sig, nd_f, nb2, tail)))

        # Pointer + offset swap (strictly balanced parens & ONLY non-constant offsets — NEVER corrupt `((s8 *)(base) + (0xOFF))`!)
        pm = re.search(r"\((?:unsigned char|u8|s8)\s*\*\)\s*\(([^()]+)\)\s*\+\s*(\([^()]+\)|[A-Za-z_]\w*)", ln)
        if pm:
            a, b = pm.group(1), pm.group(2)
            b_inner = b.strip("() ")
            # Never swap constant immediate offsets (uses addiu, not addu, and avoids corrupting struct casts!)
            if not re.match(r"^-?(?:0x[0-9a-fA-F]+|\d+)[UuLl]*$", b_inner):
                for tag, rep in (
                    ("u32swap", f"(void *)((u32)({b}) + (u32)({a}))"),
                    ("ptrswap", f"({b} + (u8 *)({a}))"),
                ):
                    nb = list(body)
                    nb[bi] = ln[:pm.start()] + rep + ln[pm.end():]
                    cands.append((f"B5_RS2_{tag}_L{bi}", ta._join_top_fn(hdr, sig, decls, nb, tail)))
        # General RS-2 `&base[idx]` -> bound-temp `(u32)(idx)*sizeof + (u32)_rs2b` (fixes func_8006f448 dw=1!)
        am_idx = re.search(r"&([A-Za-z_][\w.\->]*)\[([^\]\n;]+)\]", ln)
        if am_idx:
            base_e, idx_e = am_idx.group(1), am_idx.group(2).strip()
            ind = ln[: len(ln) - len(ln.lstrip())]
            for tag, rep in (
                ("arr_u32", f"((u32)({idx_e}) * sizeof(({base_e})[0]) + (u32)({base_e}))"),
                ("arr_u32_p", f"(void *)((u32)({idx_e}) * sizeof(({base_e})[0]) + (u32)({base_e}))"),
            ):
                nb = list(body)
                nb[bi] = ln[:am_idx.start()] + rep + ln[am_idx.end():]
                cands.append((f"B5_RS2_{tag}_L{bi}", ta._join_top_fn(hdr, sig, decls, nb, tail)))
            # Bound-temp version: `{ void *_rs2b = (void *)(base); <stmt using _rs2b> }`
            # Forces base into a pseudo-reg BEFORE the add so GCC emits `addu rd, offset, base`!
            if ln.strip().endswith(";") and not re.match(r"^\s*(?:if|else|for|while|switch|return)\b", ln):
                for tag, cast_p in (("arr_bt", ""), ("arr_bt_v", "(void *)")):
                    rep_bt = f"{cast_p}((u32)({idx_e}) * sizeof(({base_e})[0]) + (u32)_rs2b)"
                    stmt_bt = (ln[:am_idx.start()] + rep_bt + ln[am_idx.end():]).strip()
                    nb = list(body)
                    nb[bi] = f"{ind}{{ void *_rs2b = (void *)({base_e}); {stmt_bt} }}"
                    cands.append((f"B5_RS2_{tag}_L{bi}", ta._join_top_fn(hdr, sig, decls, nb, tail)))

        # Inverse RS-2: `((T *)((u32)BASE + (u32)(IDX * sizeof(T))))->FLD` -> `p = &BASE[IDX]; p->FLD`
        # Using existing top-level `T *` local (or adding top-level decl, fixes ovl35_80165328!)
        inv_m = re.search(
            r"\(\(([A-Za-z_]\w*)\s*\*\)\(\(u32\)\s*([A-Za-z_][\w.\->]*)\s*\+\s*\(u32\)\(\s*([A-Za-z_]\w*)\s*\*\s*sizeof\(\1\)\s*\)\)\)->([A-Za-z_]\w*)",
            ln,
        )
        if inv_m:
            ty_e, base_e, idx_e, fld_e = inv_m.groups()
            ind = ln[: len(ln) - len(ln.lstrip())]
            nb = list(body)
            nb[bi] = ln[:inv_m.start()] + f"{base_e}[{idx_e}].{fld_e}" + ln[inv_m.end():]
            cands.append((f"B5_invRS2_direct_L{bi}", ta._join_top_fn(hdr, sig, decls, nb, tail)))
            # Reuse existing top-level `ty_e *p;` if declared, else add top-level `ty_e *_ip;`
            exist_ptrs = [re.search(rf"\b{re.escape(ty_e)}\s*\*\s*([A-Za-z_]\w*)\s*;", d).group(1) for d in decls if re.search(rf"\b{re.escape(ty_e)}\s*\*\s*([A-Za-z_]\w*)\s*;", d)]
            ptr_cands = exist_ptrs[:2] + ["_ip"]
            for pnm in ptr_cands:
                nd_p = list(decls)
                if pnm == "_ip":
                    nd_p.append(f"    {ty_e} *_ip;")
                stmt_p = (ln[:inv_m.start()] + f"{pnm}->{fld_e}" + ln[inv_m.end():]).strip()
                nb2 = list(body)
                nb2[bi : bi + 1] = [f"{ind}{pnm} = &{base_e}[{idx_e}];", f"{ind}{stmt_p}"]
                cands.append((f"B5_invRS2_top_{pnm}_L{bi}", ta._join_top_fn(hdr, sig, nd_p, nb2, tail)))

        # B5b-1: Call-arg pointer base extraction (`&arg0->f234[0].f38` -> `p = arg0->f234; ... &p->f38`, fixes ovl19_801628a8!)
        ca_m = re.search(r"&([A-Za-z_]\w*->[A-Za-z_]\w*)\[0\]\.([A-Za-z_]\w*)", ln)
        if ca_m:
            ptr_expr, fld_nm = ca_m.group(1), ca_m.group(2)
            ind = ln[: len(ln) - len(ln.lstrip())]
            # Find existing pointer locals in decls (prefer struct pointers like `Part *p;`)
            ptr_locals = [re.search(r"\*\s*([A-Za-z_]\w*)\s*;\s*$", d).group(1) for d in decls if "*" in d and re.search(r"\*\s*([A-Za-z_]\w*)\s*;\s*$", d)]
            for pnm in ptr_locals[:3]:
                nb = list(body)
                nb[bi : bi + 1] = [f"{ind}{pnm} = {ptr_expr};", ln[:ca_m.start()] + f"&{pnm}->{fld_nm}" + ln[ca_m.end():]]
                cands.append((f"B5_callptr_{pnm}_L{bi}", ta._join_top_fn(hdr, sig, decls, nb, tail)))

        # B5b-2: Condition subexpression extraction out of `if (...)` (fixes ovl17_80166b94, ovl23_801622f4, func_8004b0a8!)
        if re.match(r"^\s*(?:\}\s*else\s+)?if\s*\(", ln):
            ind = ln[: len(ln) - len(ln.lstrip())]
            # Extract `((expr) & mask)`, `(var >> k)`, or `*ptr` from condition into a top-level local temp
            sub_pats = [
                ("mask", r"\(\([^()]+?\)\s*&\s*(?:0x[0-9a-fA-F]+|\d+)\)", "s32"),
                ("shift", r"\([A-Za-z_]\w*\s*(?:>>|<<)\s*(?:0x[0-9a-fA-F]+|\d+)\)", "u32"),
                ("deref", r"\*[A-Za-z_]\w+\b", "u32"),
            ]
            for stag, spat, def_ty in sub_pats:
                sm = re.search(spat, ln)
                if sm:
                    sub_e = sm.group(0)
                    for ty_try in (def_ty, "s32" if def_ty == "u32" else "u32", "u8"):
                        if stag != "deref" and ty_try == "u8":
                            continue
                        tnm = f"_if_{stag}"
                        nd_t = list(decls)
                        if not any(re.search(rf"\b{tnm}\b", d) for d in nd_t):
                            nd_t.append(f"    {ty_try} {tnm};")
                        nb = list(body)
                        nb[bi : bi + 1] = [f"{ind}{tnm} = {sub_e};", ln[:sm.start()] + tnm + ln[sm.end():]]
                        cands.append((f"B5_ifext_{stag}_{ty_try}_L{bi}", ta._join_top_fn(hdr, sig, nd_t, nb, tail)))

        # B5b-3: Split 3-term chained add (`x = a + b + c;` -> `t = a + b; x = t + c;`, fixes ovl23_801622f4!)
        m_add3 = re.match(r"^([ \t]*)([A-Za-z_]\w*)\s*=\s*([A-Za-z_]\w*)\s*\+\s*([A-Za-z0-9_x]+)\s*\+\s*([A-Za-z0-9_x]+)\s*;\s*$", ln)
        if m_add3:
            ind, lhs, a, b, c = m_add3.groups()
            for ty_t in ("u32", "s32"):
                tnm = "_d1"
                nd_t = decls + ([f"    {ty_t} {tnm};"] if not any(re.search(rf"\b{tnm}\b", d) for d in decls) else [])
                nb = list(body)
                nb[bi : bi + 1] = [f"{ind}{tnm} = {a} + {b};", f"{ind}{lhs} = {tnm} + {c};"]
                cands.append((f"B5_add3_{ty_t}_L{bi}", ta._join_top_fn(hdr, sig, nd_t, nb, tail)))

        # B5b-5: Pure-regalloc clean temp extraction (`op_dw <= 2, size_diff == 0`):
        # Split `if ((u32)(a - b) <= c)` -> `u32 _rc = a - b; if (_rc <= c)` or `x = a + b->f;` -> `s32 _rt = b->f; x = a + _rt;`
        if diff_info.get("op_dw", 99) <= 2 and diff_info.get("size_diff", 99) == 0:
            ind_e = ln[: len(ln) - len(ln.lstrip())]
            m_cast_sub = re.search(r"\((u32|s32)\)\s*\(([A-Za-z_]\w*\s*[+\-]\s*[A-Za-z_]\w*)\)", ln)
            if m_cast_sub:
                cty, inner_e = m_cast_sub.groups()
                tnm = "_rc0"
                nd_e = decls + ([f"    {cty} {tnm};"] if not any(re.search(rf"\b{tnm}\b", d) for d in decls) else [])
                nb = list(body)
                nb[bi : bi + 1] = [f"{ind_e}{tnm} = {inner_e};", ln[:m_cast_sub.start()] + tnm + ln[m_cast_sub.end():]]
                cands.append((f"B5_cast_temp_L{bi}", ta._join_top_fn(hdr, sig, nd_e, nb, tail)))
                # If exact pattern occurs multiple times (like func_8005ab48!), apply to ALL occurrences!
                pat_txt = m_cast_sub.group(0)
                if sum(1 for b_l in body if pat_txt in b_l) >= 2:
                    nb_all = []
                    for b_l in body:
                        if pat_txt in b_l:
                            bi_ind = b_l[: len(b_l) - len(b_l.lstrip())]
                            nb_all.append(f"{bi_ind}{tnm} = {inner_e};")
                            nb_all.append(b_l.replace(pat_txt, tnm))
                        else:
                            nb_all.append(b_l)
                    cands.append((f"B5_cast_temp_all_L{bi}", ta._join_top_fn(hdr, sig, nd_e, nb_all, tail)))

        # B5b-4: Extract struct field `p->fX` load out of hotspot array index or arithmetic expr (fixes func_8008d160!)
        fld_ms = list(re.finditer(r"\b([A-Za-z_]\w*->[A-Za-z_]\w+)\b", ln))
        if fld_ms and not ln.strip().startswith(("if", "else", "for", "while", "switch", "return")):
            ind = ln[: len(ln) - len(ln.lstrip())]
            seen_f = set()
            for fm in fld_ms[:3]:
                fe = fm.group(1)
                if fe in seen_f or ln.lstrip().startswith(fe + " ="):
                    continue
                seen_f.add(fe)
                tnm = "_fl0"
                nd_t = decls + ([f"    u32 {tnm};"] if not any(re.search(rf"\b{tnm}\b", d) for d in decls) else [])
                nb = list(body)
                nb[bi : bi + 1] = [f"{ind}{tnm} = {fe};", ln.replace(fe, tnm)]
                cands.append((f"B5_fldext_{fe.split('->')[1]}_L{bi}", ta._join_top_fn(hdr, sig, nd_t, nb, tail)))

        # Repeated lvalue CSE on hotspot line (e.g. `A.f * A.f` -> `v = A.f; ... v * v`, fixes func_8005791c!)
        lvals = re.findall(r"\b[A-Za-z_]\w*(?:(?:\.|->)[A-Za-z_]\w+)+\b", ln)
        seen_lv = set()
        for lv in lvals:
            if lv in seen_lv or lvals.count(lv) < 2:
                continue
            seen_lv.add(lv)
            ind = ln[: len(ln) - len(ln.lstrip())]
            # Try hoisting into existing local vars or fresh block temp (handling initialized decl lines cleanly)
            m_id = re.match(r"^([ \t]*)(s32|u32|f32|s16|u16|s8|u8)\s+([A-Za-z_]\w*)\s*=\s*(.+;\s*)$", ln)
            # Collect candidate local vars from top-level decls & earlier body lines
            cand_vs = [re.search(r"\b([A-Za-z_]\w*)\s*;\s*$", d).group(1) for d in decls if re.search(r"\b([A-Za-z_]\w*)\s*;\s*$", d)]
            for b_ln in body[:bi]:
                mm = re.match(r"^\s*(?:s32|u32|s16|u16)\s+([A-Za-z_]\w*)\s*[;=]", b_ln)
                if mm and mm.group(1) not in cand_vs:
                    cand_vs.append(mm.group(1))
            for cv in cand_vs[:4]:
                if m_id:
                    # Split `T x = expr(lv, lv);` into `T x; cv = lv; x = expr(cv, cv);`
                    nb = list(body)
                    nb[bi : bi + 1] = [
                        f"{ind}{m_id.group(2)} {m_id.group(3)};",
                        f"{ind}{cv} = {lv};",
                        f"{ind}{m_id.group(3)} = {m_id.group(4).replace(lv, cv)}",
                    ]
                    cands.append((f"B5_cse_lv_{cv}_L{bi}", ta._join_top_fn(hdr, sig, decls, nb, tail)))
                elif not re.match(r"^\s*(?:if|else|for|while|switch|return)\b", ln):
                    nb = list(body)
                    nb[bi : bi + 1] = [f"{ind}{cv} = {lv};", ln.replace(lv, cv)]
                    cands.append((f"B5_cse_lv_{cv}_L{bi}", ta._join_top_fn(hdr, sig, decls, nb, tail)))
        # Simple commutative binop `X + Y` or `X * Y`
        for op_ch, otag in (("+", "add"), ("*", "mul"), ("|", "or"), ("&", "and")):
            bm = re.search(rf"\b([A-Za-z_]\w*)\s*{re.escape(op_ch)}\s*([A-Za-z_]\w*)\b", ln)
            if bm and bm.group(1) != bm.group(2) and op_ch * 2 not in ln[bm.start() - 1 : bm.end() + 1]:
                nb = list(body)
                nb[bi] = ln[:bm.start()] + f"{bm.group(2)} {op_ch} {bm.group(1)}" + ln[bm.end():]
                cands.append((f"B5_comm_{otag}_L{bi}", ta._join_top_fn(hdr, sig, decls, nb, tail)))

        # 2) Signedness flip ONLY on hotspot lines
        for a, b in (("s8", "u8"), ("u8", "s8"), ("s16", "u16"), ("u16", "s16"), ("s32", "u32"), ("u32", "s32")):
            if f"({a} *)" in ln:
                nb = list(body)
                nb[bi] = ln.replace(f"({a} *)", f"({b} *)", 1)
                cands.append((f"B5_sign_{a}_{b}_L{bi}", ta._join_top_fn(hdr, sig, decls, nb, tail)))

        # 3) Lever 36: Opaque constant/copy mask `(x | ((x << 1) & 1U))` on simple assignments in hotspot
        am = re.match(r"^([ \t]*)([A-Za-z_]\w*)\s*=\s*([^;{}\n]+);\s*$", ln)
        if am and "<< 1) & 1U" not in ln and "func_" not in ln:
            ind, lhs, rhs = am.groups()
            nb = list(body)
            nb[bi] = f"{ind}{lhs} = ((u32)({rhs}) | (((u32)({rhs}) << 1) & 1U));"
            cands.append((f"B5_L36_L{bi}", ta._join_top_fn(hdr, sig, decls, nb, tail)))

    return cands


# ---------------------------------------------------------------------------
# Analytical Rule B6: Branch-Likely, Ternary, & Return-Shape Patcher (Levers 6, 33, 45)
# ---------------------------------------------------------------------------
def _rule_b6_branch_reorg(src: str, diff_info: dict, hotspot_lines: list) -> list:
    parsed = ta._split_top_fn(src)
    if not parsed:
        return []
    hdr, sig, decls, body, tail = parsed
    cands = []

    # 1) Lever 45: `var = 0; if (cond) { ... }` -> `if (cond) { ... } else { var = 0; }`
    for i in range(len(body) - 1):
        m_init = re.match(r"^([ \t]*)([A-Za-z_]\w*)\s*=\s*([^;{}\n]+);\s*$", body[i])
        m_if = re.match(r"^([ \t]*)if\s*\((.+)\)\s*\{\s*$", body[i + 1])
        if m_init and m_if and m_init.group(1) == m_if.group(1):
            ind, vnm, val = m_init.groups()
            # Find matching closing brace of this `if`
            depth = 1
            j = i + 2
            while j < len(body) and depth > 0:
                depth += body[j].count("{") - body[j].count("}")
                j += 1
            close_i = j - 1
            if close_i < len(body) and body[close_i].strip() == "}" and not (close_i + 1 < len(body) and body[close_i + 1].strip().startswith("else")):
                nb = list(body)
                nb.pop(i)
                nb[close_i - 1] = f"{ind}}} else {{ {vnm} = {val}; }}"
                cands.append((f"B6_L45_else_{vnm}_L{i}", ta._join_top_fn(hdr, sig, decls, nb, tail)))

    # 2) Simple `if (c) { x = A; } else { x = B; }` -> `x = (c) ? (A) : (B);` (RS-4)
    body_txt = "\n".join(body)
    m_ie = re.search(
        r"([ \t]*)if\s*\(([^;\n{}]+)\)\s*\{\s*([A-Za-z_]\w*)\s*=\s*([^;\n{}]+);\s*\}\s*else\s*\{\s*\3\s*=\s*([^;\n{}]+);\s*\}",
        body_txt,
    )
    if m_ie:
        ind, cond, var, a, b = m_ie.groups()
        ntxt = body_txt[:m_ie.start()] + f"{ind}{var} = ({cond.strip()}) ? ({a.strip()}) : ({b.strip()});" + body_txt[m_ie.end():]
        cands.append(("B6_RS4_ternary", ta._join_top_fn(hdr, sig, decls, ntxt.splitlines(), tail)))

    # 3) Invert `if (A == B)` <-> `if (A != B)` on simple if/else blocks
    for i in range(len(body)):
        mi = re.match(r"^([ \t]*)if\s*\(([^;\n{}]+?)\s*(==|!=)\s*([^;\n{}]+?)\)\s*\{\s*$", body[i])
        if mi:
            ind, a, op, b = mi.groups()
            # Check for single-block if { ... } else { ... }
            depth, j = 1, i + 1
            while j < len(body) and depth > 0:
                depth += body[j].count("{") - body[j].count("}")
                j += 1
            if j - 1 < len(body) and re.match(r"^\s*\}\s*else\s*\{\s*$", body[j - 1]):
                k, depth2 = j, 1
                while k < len(body) and depth2 > 0:
                    depth2 += body[k].count("{") - body[k].count("}")
                    k += 1
                if k - 1 < len(body) and body[k - 1].strip() == "}":
                    inv_op = "!=" if op == "==" else "=="
                    nb = (
                        body[:i]
                        + [f"{ind}if ({a.strip()} {inv_op} {b.strip()}) {{"]
                        + body[j : k - 1]
                        + [f"{ind}}} else {{"]
                        + body[i + 1 : j - 1]
                        + [f"{ind}}}"]
                        + body[k:]
                    )
                    cands.append((f"B6_invert_if_L{i}", ta._join_top_fn(hdr, sig, decls, nb, tail)))
                    break

    return cands


# ---------------------------------------------------------------------------
# Main Tier B Iterative White-Box Loop
# ---------------------------------------------------------------------------
def run_tier_b(
    src: str,
    vma: int,
    size: int,
    sec: str,
    profile: str,
    rodata_vma: int = None,
    rodata_size: int = None,
    max_rounds: int = 3,
    jobs: int = 4,
    time_limit_s: float = 8.0,
    tmp_dir: str = None,
) -> dict:
    """Run iterative white-box GCC RTL/STABS diagnosis + parallel analytical rule solver."""
    import concurrent.futures as cf
    import time

    t0 = time.time()
    own_td = None
    if tmp_dir is None:
        own_td = tempfile.TemporaryDirectory(prefix="tierb_")
        tmp_dir = own_td.name
    compiles = [0]

    # Pre-warm caches before spawning threads
    bo.edw._load_seg(sec)
    bo.symdb.load_group_vmem(bo.group_from_section(sec))

    # Avoid O(N^2) SequenceMatcher slowdowns on huge functions (>1600 B)
    use_aligned = (size <= 1600)

    def _eval_tagged(item):
        tag, code, idx = item
        cp = os.path.join(tmp_dir, f"b_{idx}.c")
        op = os.path.join(tmp_dir, f"b_{idx}.o")
        with open(cp, "w") as f:
            f.write(code)
        r = bo.eval_candidate_zero_peek(
            vma, size, cp, o_path=op,
            profile=profile, sec=sec,
            rodata_vma=rodata_vma, rodata_size=rodata_size,
            compute_aligned=use_aligned, check_hygiene=False,
        )
        for p in (cp, op):
            if os.path.exists(p):
                try: os.remove(p)
                except OSError: pass
        return tag, code, r

    compiles[0] += 1
    _, best_c, best_r = _eval_tagged(("init", src, 0))
    best_sc = ta._score_res(best_r)
    trace = []
    last_diag = {"ok": False}
    last_hotspots = []

    for rnd in range(max_rounds):
        if ta._is_win(best_r) or not best_r.get("ok") or (time.time() - t0) >= time_limit_s:
            break
        diag = _run_whitebox_diag(best_c, profile, tmp_dir)
        last_diag = diag
        diff_info = bo.classify_binary_diff(best_r)
        hotspots = extract_hotspot_lines(best_c, best_r, diag, pad=3)
        all_hotspots = extract_hotspot_lines(best_c, best_r, diag, pad=3, include_inlines=True)
        last_hotspots = all_hotspots or hotspots

        # Build prioritized analytical candidate batch from all rules (capped at 160/round for speed)
        raw_batch = []
        raw_batch.extend(_rule_b5_hotspot_exprs(best_c, diff_info, hotspots))
        raw_batch.extend(_rule_b1_regalloc_pri(best_c, diff_info, diag, hotspots))
        raw_batch.extend(_rule_b6_branch_reorg(best_c, diff_info, hotspots))
        raw_batch.extend(_rule_b3_tbaa(best_c, diff_info, hotspots))
        raw_batch.extend(_rule_b2_reg_n_sets(best_c, diff_info, diag, hotspots))
        raw_batch.extend(_rule_b4_targeted_l30(best_c, diff_info, diag, hotspots))

        # Multi-function STABS targeting: if hotspots landed inside a `static __inline__` helper
        # above the main function (e.g. func_80051140 5836B dw=2!), run B5 AND B1 on that helper!
        main_parsed = ta._split_top_fn_with_offset(best_c)
        if main_parsed and all_hotspots:
            main_lo = main_parsed[5]
            inline_hots = [ln for ln in all_hotspots if ln < main_lo - 1]
            if inline_hots:
                inl_parsed = _split_fn_containing_line(best_c, inline_hots[0])
                if inl_parsed:
                    raw_batch.extend(_rule_b5_hotspot_exprs(best_c, diff_info, inline_hots, parsed_override=inl_parsed))
                    raw_batch.extend(_rule_b1_regalloc_pri(best_c, diff_info, diag, inline_hots, parsed_override=inl_parsed))

        seen = {best_c}
        batch = []
        for tag, code in raw_batch:
            if code not in seen:
                seen.add(code)
                batch.append((tag, code, len(batch) + 1))
            if len(batch) >= 240:
                break
        if not batch:
            break

        improved = False
        # Evaluate in parallel chunks of `jobs*2` so we short-circuit quickly on a match!
        chunk_sz = max(4, jobs * 2)
        with cf.ThreadPoolExecutor(max_workers=jobs) as ex:
            for off in range(0, len(batch), chunk_sz):
                if (time.time() - t0) >= time_limit_s:
                    break
                chunk = batch[off : off + chunk_sz]
                compiles[0] += len(chunk)
                for tag, code, r in ex.map(_eval_tagged, chunk):
                    sc = ta._score_res(r)
                    if sc < best_sc:
                        best_c, best_r, best_sc = code, r, sc
                        improved = True
                        trace.append(f"r{rnd}:{tag} -> dw={r['dw']} op={r['op_dw']} al={r['aligned_dw']} szd={r['size_diff']}")
                        if ta._is_win(r):
                            break
                if ta._is_win(best_r):
                    break
        if not improved:
            break

    # Refresh final hotspot lines (including static inline helpers!) for Tier C / permuter handoff
    if not ta._is_win(best_r) and best_r.get("ok") and (time.time() - t0) < time_limit_s + 2.0:
        last_diag = _run_whitebox_diag(best_c, profile, tmp_dir)
        last_hotspots = extract_hotspot_lines(best_c, best_r, last_diag, pad=4, include_inlines=True)

    if own_td is not None:
        own_td.cleanup()

    return {
        "matched": ta._is_win(best_r),
        "code": best_c,
        "profile": profile,
        "eval": best_r,
        "compiles": compiles[0],
        "trace": trace,
        "diag": last_diag,
        "hotspot_lines": last_hotspots,
    }


if __name__ == "__main__":
    import glob, json
    # Smoke-test Tier A -> Tier B on ovl11_80167ba4 (Hard H1!) and func_8007d9e0 (w7_p2)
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
        (".ovl01.text1", "0x8007d9e0", 208, "func_8007d9e0"),
        (".ovl14.text", "0x801640a0", 244, "ovl14_801640a0"),
    ]:
        b = m2c_base[(sec, vma_s)]
        ra = ta.run_tier_a(b["standalone_c"], int(vma_s, 16), sz, sec, nm)
        rb = run_tier_b(ra["code"], int(vma_s, 16), sz, sec, ra["profile"])
        print(f"{nm:18s} | A: dw={ra['eval'].get('dw')} ({ra['compiles']}c) -> B: matched={rb['matched']} dw={rb['eval'].get('dw')} ({rb['compiles']}c) | hotspots={rb['hotspot_lines'][:8]} | B_trace={rb['trace']}")
