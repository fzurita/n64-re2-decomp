#!/usr/bin/env python3
"""global_struct_db.py — Whole-Program Zero-Peeking Shared Struct, Array & Interprocedural Type DB.

Scans all retail MIPS functions in `boot + ovl01 + active overlay` (using ONLY
`config/functions.json`, raw retail binary segments, and disassembled `m2c_asm/*.s` symbol names;
NEVER peeking at `decomp/src/matching/` or `config/tu_map.json`) in ~0.7s per overlay group to infer:

  1. Shared global struct layouts (`D_800c76b0`, `D_8012bf98`, `ovlXX_D_...`) with automatic
     large-offset base anchoring (`D_800c76b0 + 0x18000 + 0x1A7A -> D_800c76b0.f_19a7a`).
  2. Shared global pointer-to-struct layouts (`D_800ebb94`, `D_80114f2c`, ...).
  3. Global stride-iterated array detection (`D_801310fc` stride 4 -> array of element structs,
     never a monolithic struct that breaks `&D_... + 1`!).
  4. Interprocedural pointer-argument unification (Union-Find over `(fn_vma, arg_idx)` across
     caller->callee edges, type-compatibility-guarded so generic `void *` utilities like `memcpy`
     never merge unrelated structs), plus 2-level nested sub-pointers up to offset `0x4000`
     (e.g. `arg0->f_234->f_11ee`).
"""
import bisect
import glob
import json
import os
import re
import struct
import sys
import time
from collections import Counter, defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)

import binary_oracle as bo
import re2_symdb as symdb

_OP_MEM_TYPE = {
    0x20: ("s8", 1),   # lb
    0x24: ("u8", 1),   # lbu
    0x28: ("u8", 1),   # sb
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
_TYPE_SIZE = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4, "f32": 4, "f64": 8, "void *": 4}
_TYPE_ALIGN = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4, "f32": 4, "f64": 8, "void *": 4}

_GLOBAL_DB_CACHE = {}
_FUNC_LIST_CACHE = None
_ASM_DATA_SYMS_CACHE = {}


def _load_all_functions() -> list:
    global _FUNC_LIST_CACHE
    if _FUNC_LIST_CACHE is None:
        raw = json.loads((bo.DECOMP_DIR / "config" / "functions.json").read_text())
        _FUNC_LIST_CACHE = raw["functions"] if isinstance(raw, dict) and "functions" in raw else raw
    return _FUNC_LIST_CACHE


def _collect_group_data_syms(group: str) -> set:
    """Zero-peeking: collect all `D_XXXXXXXX` / `ovlXX_D_XXXXXXXX` VMAs referenced in `m2c_asm/*.s`."""
    if group in _ASM_DATA_SYMS_CACHE:
        return _ASM_DATA_SYMS_CACHE[group]
    syms = set()
    groups_to_scan = ["boot", "ovl01"] + ([group] if group not in ("boot", "ovl01") else [])
    pat = re.compile(r"\b(?:ovl\d+_)?D_([0-9a-f]{8})\b")
    for g in groups_to_scan:
        adir = bo.DECOMP_DIR / "build" / f"m2c_{g}" / "m2c_asm"
        if not adir.is_dir():
            continue
        for p in adir.glob("*.s"):
            try:
                txt = p.read_text(errors="ignore")
            except OSError:
                continue
            for h in pat.findall(txt):
                syms.add(int(h, 16))
    _ASM_DATA_SYMS_CACHE[group] = syms
    return syms


def _pick_vote_size(votes: Counter) -> int:
    """Return dominant byte size (1, 2, 4, 8) for compatibility checks."""
    sz_ctr = Counter()
    for k, cnt in votes.items():
        if k.startswith("PTR:"):
            sz_ctr[4] += cnt * 3
        elif ":" in k:
            ty = k.split(":", 1)[1]
            sz_ctr[_TYPE_SIZE.get(ty, 4)] += cnt * (2 if k.startswith("L:") else 1)
    return sz_ctr.most_common(1)[0][0] if sz_ctr else 4


def _votes_compatible(v1: dict, v2: dict) -> bool:
    """Check if two {offset: Counter} layouts are type-size compatible on shared offsets.
    Prevents polymorphic helpers (memcpy/memset) from polluting unrelated structs."""
    if not v1 or not v2:
        return True
    shared = set(v1.keys()) & set(v2.keys())
    if not shared:
        return True
    conflicts = 0
    for off in shared:
        if _pick_vote_size(v1[off]) != _pick_vote_size(v2[off]):
            conflicts += 1
    # Allow <=15% minor overlap noise (e.g. union s32/s16 fixed-point) but reject incompatible layouts
    return conflicts <= max(1, int(len(shared) * 0.15))


def _is_in_group_blobs(fn: dict, group: str) -> bool:
    b = fn.get("blob") or ""
    if b in ("boot", "ovl01"):
        return True
    return b == group


def build_global_struct_db(group: str) -> dict:
    """Scan all retail functions in `boot + ovl01 + group` and return unified struct/array/arg DB."""
    if group in _GLOBAL_DB_CACHE:
        return _GLOBAL_DB_CACHE[group]

    t0 = time.time()
    all_fns = _load_all_functions()
    grp_fns = [f for f in all_fns if _is_in_group_blobs(f, group)]
    vmem = symdb.load_group_vmem(group)

    # 1) Known global data symbol VMAs from m2c_asm (zero-peeking)
    data_syms = _collect_group_data_syms(group)
    # Remove any symbol that is actually a code VMA
    fn_vmas = {int(f["vma"], 0) if isinstance(f["vma"], str) else int(f["vma"]) for f in grp_fns}
    data_syms -= fn_vmas
    sorted_dsyms = sorted(data_syms)

    # Large base anchors: symbols whose gap to the next symbol is >= 0x400 (e.g. D_800c76b0!)
    # or any known symbol when addr itself is NOT in data_syms.
    def _anchor_gaddr(addr: int) -> tuple:
        if addr in data_syms:
            return ("gaddr", addr, 0)
        idx = bisect.bisect_right(sorted_dsyms, addr) - 1
        if idx >= 0:
            base = sorted_dsyms[idx]
            delta = addr - base
            if 0 < delta <= 0x30000:
                return ("gaddr", base, delta)
        return ("gaddr", addr, 0)

    # Global accumulators
    gaddr_votes = defaultdict(lambda: defaultdict(Counter))   # base_vma -> off -> Counter
    flat_addr_votes = defaultdict(Counter)                    # exact_vma -> Counter (symbol-independent!)
    gptr_votes = defaultdict(lambda: defaultdict(Counter))    # ptr_vma -> off -> Counter
    garr_strides = defaultdict(Counter)                       # base_vma -> stride -> count

    # Per-function arg/sub accumulators + interprocedural call edges
    fn_arg_votes = defaultdict(lambda: defaultdict(Counter))  # (fn_vma, aidx) -> off -> Counter
    fn_sub_votes = defaultdict(lambda: defaultdict(Counter))  # (fn_vma, aidx, off1) -> off2 -> Counter
    arg_edges = Counter()                                     # ((f_vma, fa), (g_vma, ga)) -> count
    arg_gaddr_edges = Counter()                               # ((g_vma, ga), gvma) -> count
    arg_gptr_edges = Counter()                                # ((g_vma, ga), gvma) -> count
    sub_to_arg_edges = Counter()                              # ((f_vma, fa, off1), (g_vma, ga)) -> count

    # 2) Fast single-pass MIPS scan across all functions in boot + ovl01 + group
    for f in grp_fns:
        fvma = int(f["vma"], 0) if isinstance(f["vma"], str) else int(f["vma"])
        fsz = int(f.get("code_size") or f["size"])
        sec = f["section"]
        if fsz < 8:
            continue
        try:
            words = bo.get_retail_words(fvma, fsz, sec)
        except Exception:
            continue

        env = {4: ("arg", 0), 5: ("arg", 1), 6: ("arg", 2), 7: ("arg", 3)}
        saved_env = {}

        for w in words:
            op = (w >> 26) & 0x3F
            rs = (w >> 21) & 0x1F
            rt = (w >> 16) & 0x1F
            rd = (w >> 11) & 0x1F
            fn_code = w & 0x3F
            imm = w & 0xFFFF
            simm = imm - 0x10000 if (imm & 0x8000) else imm

            # Fast reg-move check: addu/or rd, rs, $0 or addiu rt, rs, 0
            if op == 0 and (fn_code == 0x21 or fn_code == 0x25):
                if rt == 0 and rd != 0:
                    p = env.get(rs)
                    if p is not None:
                        env[rd] = p
                        if 16 <= rd <= 23: saved_env[rd] = p
                    else:
                        env.pop(rd, None)
                    continue
                if rs == 0 and rd != 0:
                    p = env.get(rt)
                    if p is not None:
                        env[rd] = p
                        if 16 <= rd <= 23: saved_env[rd] = p
                    else:
                        env.pop(rd, None)
                    continue
                # Indexed/offset pointer arithmetic `addu rd, ptr, idx_or_const`
                if fn_code == 0x21 and rd != 0:
                    ps, pt = env.get(rs), env.get(rt)
                    # Fold `gaddr + const` (GCC 2.8.1's `lui+ori 0x18000; addu $v0, $v0, $a1` for large structs like D_800c76b0!)
                    if ps is not None and ps[0] == "gaddr" and pt is not None and pt[0] == "const":
                        nd = ps[2] + pt[1]
                        if 0 <= nd <= 0x30000:
                            env[rd] = ("gaddr", ps[1], nd)
                            if 16 <= rd <= 23: saved_env[rd] = env[rd]
                            continue
                    if pt is not None and pt[0] == "gaddr" and ps is not None and ps[0] == "const":
                        nd = pt[2] + ps[1]
                        if 0 <= nd <= 0x30000:
                            env[rd] = ("gaddr", pt[1], nd)
                            if 16 <= rd <= 23: saved_env[rd] = env[rd]
                            continue
                    if ps is not None and ps[0] in ("sub", "gaddr", "gptr"):
                        env[rd] = ps
                        if ps[0] == "gaddr" and ps[2] == 0:
                            garr_strides[ps[1]][0] += 1  # indexed array indicator
                        continue
                    if pt is not None and pt[0] in ("sub", "gaddr", "gptr"):
                        env[rd] = pt
                        if pt[0] == "gaddr" and pt[2] == 0:
                            garr_strides[pt[1]][0] += 1
                        continue
                    env.pop(rd, None)
                    continue

            # lui rt, imm
            if op == 0x0F:
                if rt != 0:
                    env[rt] = ("hi", imm)
                continue

            # ori rt, rs, imm: combine with `hi` to track large constants (e.g. `lui 1; ori 0x8000` = `0x18000`!)
            if op == 0x0D and rt != 0:
                ps = env.get(rs)
                if ps is not None and ps[0] == "hi":
                    val = ((ps[1] << 16) | imm) & 0xFFFFFFFF
                    if 0 < val <= 0x30000:
                        env[rt] = ("const", val)
                        if 16 <= rt <= 23: saved_env[rt] = env[rt]
                        continue
                env.pop(rt, None)
                continue

            # addiu rt, rs, simm
            if op == 0x09 and rt != 0:
                ps = env.get(rs)
                if simm == 0:
                    if ps is not None:
                        env[rt] = ps
                        if 16 <= rt <= 23: saved_env[rt] = ps
                    else:
                        env.pop(rt, None)
                    continue
                if ps is not None:
                    pk = ps[0]
                    if pk == "hi":
                        addr = ((ps[1] << 16) + simm) & 0xFFFFFFFF
                        if (((addr + 0x8000) >> 16) & 0xFFFF) == ps[1] and 0x80000000 <= addr < 0x80800000:
                            anch = _anchor_gaddr(addr)
                            env[rt] = anch
                            if 16 <= rt <= 23: saved_env[rt] = anch
                            continue
                        if 0 < addr <= 0x30000:
                            env[rt] = ("const", addr)
                            if 16 <= rt <= 23: saved_env[rt] = env[rt]
                            continue
                    elif pk == "gaddr":
                        gv, delta = ps[1], ps[2]
                        # Self-increment `addiu r, r, stride` on global pointer -> stride array!
                        if rt == rs and 2 <= abs(simm) <= 0x400:
                            garr_strides[gv][abs(simm)] += 1
                        nd = delta + simm
                        if 0 <= nd <= 0x30000:
                            env[rt] = ("gaddr", gv, nd)
                            if 16 <= rt <= 23: saved_env[rt] = env[rt]
                            continue
                env.pop(rt, None)
                continue

            # Memory load/store
            if op in _OP_MEM_TYPE:
                ty, sz = _OP_MEM_TYPE[op]
                is_load = op in _LOAD_OPS
                tag = ("L:" if is_load else "S:") + ty
                ps = env.get(rs)
                if ps is not None:
                    pk = ps[0]
                    if pk == "hi":
                        addr = ((ps[1] << 16) + simm) & 0xFFFFFFFF
                        if (((addr + 0x8000) >> 16) & 0xFFFF) == ps[1] and 0x80000000 <= addr < 0x80800000:
                            flat_addr_votes[addr][tag] += 1
                            anch = _anchor_gaddr(addr)
                            if anch[2] > 0:
                                gaddr_votes[anch[1]][anch[2]][tag] += 1
                            elif is_load and op == 0x23 and rt != 0:
                                env[rt] = ("gptr", addr)
                                if 16 <= rt <= 23: saved_env[rt] = env[rt]
                                continue
                    elif pk == "arg":
                        aidx = ps[1]
                        if 0 <= simm <= 0x4000:
                            fn_arg_votes[(fvma, aidx)][simm][tag] += 1
                            if is_load and op == 0x23 and rt != 0:
                                env[rt] = ("sub", aidx, simm)
                                if 16 <= rt <= 23: saved_env[rt] = env[rt]
                                continue
                    elif pk == "sub":
                        _, aidx, off1 = ps
                        if 0 <= simm <= 0x4000:
                            fn_sub_votes[(fvma, aidx, off1)][simm][tag] += 1
                            fn_arg_votes[(fvma, aidx)][off1][f"PTR:{off1}"] += 1
                    elif pk == "gptr":
                        if 0 <= simm <= 0x4000:
                            gptr_votes[ps[1]][simm][tag] += 1
                    elif pk == "gaddr":
                        tot_off = ps[2] + simm
                        if 0 <= tot_off <= 0x30000:
                            gaddr_votes[ps[1]][tot_off][tag] += 1
                            flat_addr_votes[(ps[1] + tot_off) & 0xFFFFFFFF][tag] += 1
                if is_load and rt != 0 and op < 0x30:
                    env.pop(rt, None)
                continue

            # Call (`jal target`): record interprocedural pointer-arg flow edges!
            if op == 0x03:
                tgt = (fvma & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
                if tgt in fn_vmas and tgt != fvma:
                    for ak in range(4):
                        pa = env.get(4 + ak)
                        if pa is None:
                            continue
                        if pa[0] == "arg":
                            arg_edges[((fvma, pa[1]), (tgt, ak))] += 1
                        elif pa[0] == "sub":
                            sub_to_arg_edges[((fvma, pa[1], pa[2]), (tgt, ak))] += 1
                        elif pa[0] == "gaddr" and pa[2] == 0:
                            arg_gaddr_edges[((tgt, ak), pa[1])] += 1
                        elif pa[0] == "gptr":
                            arg_gptr_edges[((tgt, ak), pa[1])] += 1
                # Clobber caller-saved regs, restore callee-saved
                for r in list(env):
                    if r not in saved_env:
                        env.pop(r, None)
                for r, p in saved_env.items():
                    env[r] = p
                continue

            # jalr clobbers caller-saved
            if op == 0 and fn_code == 0x09:
                for r in list(env):
                    if r not in saved_env:
                        env.pop(r, None)
                for r, p in saved_env.items():
                    env[r] = p
                continue

            # Generic ALU clobber
            if op == 0 and rd != 0 and fn_code not in (0x08, 0x18, 0x19, 0x1A, 0x1B):
                env.pop(rd, None)
            elif op in (8, 10, 11, 12, 13, 14) and rt != 0:
                env.pop(rt, None)

    # 3) Interprocedural Union-Find for pointer-argument struct unification
    #    Skip high-fan-in utility callees (e.g. memcpy/memset called with incompatible structs)
    callee_indeg = Counter()
    for (src_node, dst_node), _ in arg_edges.items():
        callee_indeg[dst_node] += 1

    parent = {}
    cluster_votes = {}  # root -> {off: Counter}

    def _find(x):
        while parent.get(x, x) != x:
            parent[x] = parent.get(parent[x], parent[x])
            x = parent[x]
        return x

    # Initialize clusters for all arg nodes that have >= 1 struct offset access
    for node, votes in fn_arg_votes.items():
        if votes:
            parent[node] = node
            cluster_votes[node] = {off: Counter(c) for off, c in votes.items()}

    # Merge edges sorted by frequency (most confident first), checking type compatibility!
    for (u, v), cnt in arg_edges.most_common():
        if u not in parent or v not in parent:
            continue
        # Guard against generic void* utility functions with huge fan-in and tiny local footprint
        if callee_indeg[v] > 80 and len(fn_arg_votes[v]) <= 1:
            continue
        ru, rv = _find(u), _find(v)
        if ru == rv:
            continue
        if _votes_compatible(cluster_votes[ru], cluster_votes[rv]):
            # Merge smaller into larger
            if len(cluster_votes[ru]) < len(cluster_votes[rv]):
                ru, rv = rv, ru
            parent[rv] = ru
            cv_u = cluster_votes[ru]
            for off, ctr in cluster_votes[rv].items():
                if off in cv_u:
                    cv_u[off].update(ctr)
                else:
                    cv_u[off] = Counter(ctr)
            del cluster_votes[rv]

    # Aggregate sub-struct votes across unified parent clusters!
    cluster_sub_votes = defaultdict(lambda: defaultdict(Counter))  # (root, off1) -> off2 -> Counter
    for (fvma, aidx, off1), votes in fn_sub_votes.items():
        node = (fvma, aidx)
        if node in parent:
            r = _find(node)
            for off2, ctr in votes.items():
                cluster_sub_votes[(r, off1)][off2].update(ctr)

    # Also propagate sub-struct votes from `sub_to_arg_edges` (when `arg0->f234` is passed to callee `G($a0)`)
    for ((fvma, aidx, off1), dst_node), _ in sub_to_arg_edges.items():
        node = (fvma, aidx)
        if node in parent and dst_node in parent:
            r_src = _find(node)
            r_dst = _find(dst_node)
            dst_v = cluster_votes.get(r_dst, {})
            if dst_v and _votes_compatible(cluster_sub_votes[(r_src, off1)], dst_v):
                for off2, ctr in dst_v.items():
                    cluster_sub_votes[(r_src, off1)][off2].update(ctr)

    # Identify global stride arrays (globals iterated by a dominant stride `2 <= S <= 0x400`)
    global_array_stride = {}
    for gvma, sctr in garr_strides.items():
        # Filter out the `0` indexed marker when looking for explicit byte stride
        explicit = [(s, c) for s, c in sctr.items() if s >= 2]
        if explicit:
            explicit.sort(key=lambda x: -x[1])
            best_s, best_c = explicit[0]
            # Only classify as stride array if no field accesses exceed 0x400 (keeps huge globals like D_800c76b0 as structs!)
            max_acc = max(gaddr_votes.get(gvma, {}).keys(), default=0)
            if max_acc < 0x400:
                global_array_stride[gvma] = best_s

    db = {
        "group": group,
        "data_syms": data_syms,
        "sorted_dsyms": sorted_dsyms,
        "gaddr_votes": dict(gaddr_votes),
        "flat_addr_votes": dict(flat_addr_votes),
        "gptr_votes": dict(gptr_votes),
        "global_array_stride": global_array_stride,
        "fn_arg_votes": dict(fn_arg_votes),
        "fn_sub_votes": dict(fn_sub_votes),
        "arg_parent": parent,
        "cluster_votes": cluster_votes,
        "cluster_sub_votes": dict(cluster_sub_votes),
        "arg_gaddr_edges": arg_gaddr_edges,
        "arg_gptr_edges": arg_gptr_edges,
        "build_s": round(time.time() - t0, 2),
    }
    _GLOBAL_DB_CACHE[group] = db
    return db


def find_arg_root(db: dict, fn_vma: int, aidx: int):
    node = (fn_vma, aidx)
    p = db["arg_parent"]
    if node not in p:
        return None
    while p.get(node, node) != node:
        node = p[node]
    return node


def get_unified_arg_votes(db: dict, fn_vma: int, aidx: int, local_offsets: set = None) -> tuple:
    """Return `(merged_votes_dict, sub_votes_by_off1)` for `(fn_vma, aidx)`.

    Uses whole-program unified cluster votes for type resolution (signedness, width, sub-pointer)
    while restricting emitted offsets to `local_offsets` (plus adjacent offsets within the same
    4-byte word) when `local_offsets` is provided so `m2c` stays fast & conflict-free.
    """
    r = find_arg_root(db, fn_vma, aidx)
    if r is None:
        return {}, {}
    cv = db["cluster_votes"].get(r, {})
    if local_offsets:
        want = set(local_offsets)
        # Also include any cluster sub-pointer offsets referenced locally
        merged = {off: cv[off] for off in want if off in cv}
    else:
        merged = dict(cv)

    subs = {}
    for (cr, off1), sv in db["cluster_sub_votes"].items():
        if cr == r and (not local_offsets or off1 in local_offsets):
            subs[off1] = sv
    return merged, subs


def get_unified_global_votes(db: dict, gvma: int, is_ptr: bool, local_offsets: set = None) -> dict:
    """Return whole-program `{off: Counter}` for a global struct or global pointer.
    For non-pointer globals, combines `gaddr_votes[gvma]` with exact `flat_addr_votes[gvma + off]`
    so large-offset accesses (like `D_800c76b0 + 0x19a7a` = `0x800e112a`) get exact whole-game votes!"""
    if is_ptr:
        src = db["gptr_votes"].get(gvma, {})
        if not src:
            return {}
        if local_offsets and len(src) > 40:
            return {off: src[off] for off in local_offsets if off in src}
        return dict(src)

    flat = db["flat_addr_votes"]
    src = db["gaddr_votes"].get(gvma, {})
    out = {}
    if local_offsets:
        for off in local_offsets:
            c = Counter()
            if off in src:
                c.update(src[off])
            fv = flat.get((gvma + off) & 0xFFFFFFFF)
            if fv:
                c.update(fv)
            if c:
                out[off] = c
    else:
        for off, ctr in src.items():
            c = Counter(ctr)
            fv = flat.get((gvma + off) & 0xFFFFFFFF)
            if fv:
                c.update(fv)
            out[off] = c
    return out


if __name__ == "__main__":
    for grp in ("ovl01", "ovl22", "ovl15"):
        db = build_global_struct_db(grp)
        c76 = db["gaddr_votes"].get(0x800c76b0, {})
        ebb = db["gptr_votes"].get(0x800ebb94, {})
        print(f"Group {grp:6s}: built in {db['build_s']:.2f}s | data_syms={len(db['data_syms'])} | gaddrs={len(db['gaddr_votes'])} gptrs={len(db['gptr_votes'])} garrs={len(db['global_array_stride'])} | clusters={len(db['cluster_votes'])}")
        print(f"  D_800c76b0 total unique offsets={len(c76)} (0x19a7a={dict(c76.get(0x19a7a, {}))}, 0x19aa8={dict(c76.get(0x19aa8, {}))}, 0x2195f={dict(c76.get(0x2195f, {}))})")
        print(f"  D_800ebb94 gptr offsets={len(ebb)} | D_801310fc stride={db['global_array_stride'].get(0x801310fc)}")
    # Check unified Actor cluster across ovl22_80164480 & func_80081de8!
    db22 = build_global_struct_db("ovl22")
    for nm, fv in [("ovl22_80164480", 0x80164480), ("func_80081de8", 0x80081de8)]:
        r = find_arg_root(db22, fv, 0)
        cv = db22["cluster_votes"].get(r, {}) if r else {}
        sub234 = db22["cluster_sub_votes"].get((r, 0x234), {}) if r else {}
        print(f"  {nm} arg0 root={r} cluster_fields={len(cv)} (0x2b8={dict(cv.get(0x2b8, {}))}, 0x2ba={dict(cv.get(0x2ba, {}))}, 0x6={dict(cv.get(0x6, {}))}) | sub_234 fields={len(sub234)} (0x11ee={dict(sub234.get(0x11ee, {}))})")
