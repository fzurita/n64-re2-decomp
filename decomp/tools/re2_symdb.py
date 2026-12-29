#!/usr/bin/env python3
"""re2_symdb.py — Symbol database & MIPS O32 ABI inference for Resident Evil 2 N64 (NREE Rev A)."""
import json
import os
import re

RE2_DECOMP = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXT_SEG_DIR = os.path.join(RE2_DECOMP, "extracted", "segments")

SEG_FULL = json.load(open(os.path.join(RE2_DECOMP, "config", "segments.json")))
SEG_CFG = SEG_FULL["segments"]
BLOBS_CFG = SEG_FULL["blobs"]


def _pi(v):
    return int(v, 0) if isinstance(v, str) else int(v)


MAIN_VMA_START = 0x80000480
MAIN_VMA_END = 0x80136D90
MAIN_BSS_START = 0x80136D90
MAIN_BSS_END = 0x8016B030
OVL_VMA_START = 0x8015B030

# Build GROUPS dict: "boot", "ovl01", plus every overlay "ovl02".."ovl38"
GROUPS = {}
for bname, binfo in BLOBS_CFG.items():
    code_segs = [k for k in SEG_FULL["segment_order"] if SEG_CFG[k]["blob"] == bname and SEG_CFG[k]["kind"] == "text"]
    data_segs = [k for k in SEG_FULL["segment_order"] if SEG_CFG[k]["blob"] == bname and SEG_CFG[k]["kind"] == "data" and "rsp_" not in k]
    bvma = _pi(binfo["vma"])
    bsz = _pi(binfo["raw_size"])
    GROUPS[bname] = {
        "code_segs": code_segs,
        "data_segs": data_segs,
        "vma_start": bvma,
        "vma_end": bvma + bsz,
        "ovl_prefix": "" if bname in ("boot", "ovl01") else f"{bname}_",
    }

# Virtual concatenated image layout per group: [boot][ovl01][group if not boot/ovl01]
_VMEM_CACHE = {}


def load_group_vmem(group: str):
    """Return (vmem_bytes, seg_foff_map) where seg_foff_map[seg_name] = offset inside vmem_bytes."""
    if group in _VMEM_CACHE:
        return _VMEM_CACHE[group]
    parts = []
    blob_offs = {}
    cur = 0
    order = ["boot", "ovl01"]
    if group not in order:
        order.append(group)
    for bn in order:
        data = open(os.path.join(EXT_SEG_DIR, f"{bn}.bin"), "rb").read()
        blob_offs[bn] = cur
        parts.append(data)
        cur += len(data)
    vmem = b"".join(parts)
    seg_foffs = {}
    for sname, sc in SEG_CFG.items():
        bn = sc["blob"]
        if bn in blob_offs:
            bvma = _pi(BLOBS_CFG[bn]["vma"])
            svma = _pi(sc["vma"])
            seg_foffs[sname] = blob_offs[bn] + (svma - bvma)
    _VMEM_CACHE[group] = (vmem, seg_foffs)
    return vmem, seg_foffs


def seg_bounds(seg_name: str, group: str = "ovl01"):
    sc = SEG_CFG[seg_name]
    v0 = _pi(sc["vma"])
    sz = _pi(sc["size"])
    _, seg_foffs = load_group_vmem(group if sc["blob"] not in ("boot", "ovl01") else "ovl01")
    r0 = seg_foffs.get(seg_name, 0)
    return v0, v0 + sz, r0, sc["section"]


def vma_to_foff(vma: int, group: str = "ovl01") -> int:
    _, seg_foffs = load_group_vmem(group)
    # Check active overlay first if not resident
    check_blobs = [group] if group not in ("boot", "ovl01") else []
    check_blobs.extend(["ovl01", "boot"])
    for bn in check_blobs:
        for sname in SEG_FULL["segment_order"]:
            sc = SEG_CFG[sname]
            if sc["blob"] != bn:
                continue
            v0 = _pi(sc["vma"])
            sz = _pi(sc["size"])
            if v0 <= vma < v0 + sz:
                return seg_foffs[sname] + (vma - v0)
    raise ValueError(f"VMA {vma:#x} outside vmem for group {group}")


def is_ro_data_vma(vma: int, group: str = "ovl01") -> bool:
    check_segs = list(GROUPS["boot"]["data_segs"]) + list(GROUPS["ovl01"]["data_segs"])
    if group not in ("boot", "ovl01"):
        check_segs.extend(GROUPS[group]["data_segs"])
    for s in check_segs:
        sc = SEG_CFG[s]
        v0 = _pi(sc["vma"])
        if v0 <= vma < v0 + _pi(sc["size"]):
            return True
    return False


def is_code_vma(vma: int, group: str = "ovl01") -> bool:
    check_segs = list(GROUPS["boot"]["code_segs"]) + list(GROUPS["ovl01"]["code_segs"])
    if group not in ("boot", "ovl01"):
        check_segs.extend(GROUPS[group]["code_segs"])
    for s in check_segs:
        sc = SEG_CFG[s]
        v0 = _pi(sc["vma"])
        if v0 <= vma < v0 + _pi(sc["size"]):
            return True
    return False


class RE2SymDB:
    def __init__(self, group: str = "ovl01", decomp_dir: str = RE2_DECOMP):
        self.group = group
        self.decomp_dir = decomp_dir
        self.ovl_prefix = GROUPS[group]["ovl_prefix"]
        self.fn_names = {}
        self.data_names = {}
        self.all_symbols = {}
        self.global_types = {}
        self.matched_vmas = set()
        self.funcs = []

        # 1. Load linker/symbol_addrs.ld
        ld_path = os.path.join(decomp_dir, "linker", "symbol_addrs.ld")
        if os.path.exists(ld_path):
            for line in open(ld_path):
                m = re.match(r"^\s*(?:PROVIDE\s*\(\s*)?([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+)\s*\)?\s*;", line)
                if m:
                    nm, addr = m.group(1), int(m.group(2), 16)
                    if addr >= OVL_VMA_START:
                        if group in ("boot", "ovl01") or not nm.startswith(self.ovl_prefix):
                            continue
                    self.all_symbols.setdefault(addr, nm)
                    if is_code_vma(addr, group):
                        self.fn_names.setdefault(addr, nm)
                    else:
                        self.data_names.setdefault(addr, nm)

        # 2. Track matched ranges from config/tu_map.json
        tu_map_p = os.path.join(decomp_dir, "config", "tu_map.json")
        matched_by_sec = {}
        if os.path.exists(tu_map_p):
            for t in json.load(open(tu_map_p)).get("tus", []):
                tv = _pi(t["text_vma"])
                ts = _pi(t["text_size"])
                matched_by_sec.setdefault(t["section"], []).append((tv, tv + ts))

        # 3. Load config/functions.json
        fn_cat = json.load(open(os.path.join(decomp_dir, "config", "functions.json")))
        for f in fn_cat["functions"]:
            bname = f["blob"]
            vma = _pi(f["vma"])
            sz = _pi(f["size"])
            seg_name = f["seg"]
            sec = f["section"]
            nm = f["name"]
            if bname in ("boot", "ovl01"):
                nm = self.fn_names.get(vma) or nm
                self.fn_names[vma] = nm
                self.all_symbols.setdefault(vma, nm)
                if bname == group:
                    for ms, me in matched_by_sec.get(sec, []):
                        if ms <= vma < me:
                            self.matched_vmas.add(vma)
                            break
                    self.funcs.append((vma, sz, nm, seg_name, sec))
            elif bname == group:
                nm = self.fn_names.get(vma) or nm
                self.fn_names[vma] = nm
                self.all_symbols[vma] = nm
                for ms, me in matched_by_sec.get(sec, []):
                    if ms <= vma < me:
                        self.matched_vmas.add(vma)
                        break
                self.funcs.append((vma, sz, nm, seg_name, sec))

        self.funcs.sort(key=lambda x: x[0])

    def ensure_data_symbol(self, vma: int) -> str:
        if vma in self.all_symbols:
            return self.all_symbols[vma]
        if vma >= OVL_VMA_START and self.ovl_prefix:
            nm = f"{self.ovl_prefix}D_{vma:08x}"
        else:
            nm = f"D_{vma:08x}"
        self.data_names[vma] = nm
        self.all_symbols[vma] = nm
        return nm


def insn_gpr_effects(w: int):
    op = (w >> 26) & 0x3F
    rs = (w >> 21) & 0x1F
    rt = (w >> 16) & 0x1F
    rd = (w >> 11) & 0x1F
    fn = w & 0x3F
    reads, writes, base = set(), set(), None
    if w == 0:
        return reads, writes, base
    if op == 0x00:
        if fn in (0x00, 0x02, 0x03):
            reads.add(rt)
            if rd != 0: writes.add(rd)
        elif fn == 0x08:
            reads.add(rs)
        elif fn == 0x09:
            reads.add(rs)
            if rd != 0: writes.add(rd)
        elif fn in (0x10, 0x12):
            if rd != 0: writes.add(rd)
        elif fn in (0x11, 0x13):
            reads.add(rs)
        elif fn in (0x18, 0x19, 0x1A, 0x1B):
            reads.update((rs, rt))
        elif fn not in (0x0C, 0x0D):
            reads.update((rs, rt))
            if rd != 0: writes.add(rd)
    elif op == 0x01:
        reads.add(rs)
    elif op in (0x04, 0x05, 0x14, 0x15):
        reads.update((rs, rt))
    elif op in (0x06, 0x07, 0x16, 0x17):
        reads.add(rs)
    elif op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E):
        reads.add(rs)
        if rt != 0: writes.add(rt)
    elif op == 0x0F:
        if rt != 0: writes.add(rt)
    elif op in (0x10, 0x11):
        if rs in (0, 2) and rt != 0: writes.add(rt)
        elif rs in (4, 6): reads.add(rt)
    elif op in (0x1A, 0x1B, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x37):
        reads.add(rs); base = rs
        if rt != 0: writes.add(rt)
    elif op in (0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x3F):
        reads.update((rs, rt)); base = rs
    elif op in (0x31, 0x35, 0x39, 0x3D):
        reads.add(rs); base = rs
    reads.discard(0); writes.discard(0)
    return reads, writes, base


def insn_fpr_effects(w: int):
    op = (w >> 26) & 0x3F
    fmt = (w >> 21) & 0x1F
    ft = (w >> 16) & 0x1F
    fs = (w >> 11) & 0x1F
    fd = (w >> 6) & 0x1F
    fn = w & 0x3F
    reads, writes, mtc1 = {}, {}, None
    if op == 0x11:
        if fmt == 0:
            reads[fs] = "s"
        elif fmt == 4:
            writes[fs] = "s"; mtc1 = (ft, fs)
        elif fmt in (16, 17):
            k = "s" if fmt == 16 else "d"
            if fn in (0x00, 0x01, 0x02, 0x03):
                reads[fs] = k; reads[ft] = k; writes[fd] = k
            elif fn in (0x04, 0x05, 0x06, 0x07, 0x20, 0x21, 0x24, 0x0C, 0x0D, 0x0E, 0x0F):
                reads[fs] = k
                if fn == 0x20: writes[fd] = "s"
                elif fn == 0x21: writes[fd] = "d"
                elif fn in (0x0C, 0x0D, 0x0E, 0x0F, 0x24): writes[fd] = "w"
                else: writes[fd] = k
            elif fn >= 0x30:
                reads[fs] = k; reads[ft] = k
        elif fmt in (20, 21):
            reads[fs] = "w"
            if fn == 0x20: writes[fd] = "s"
            elif fn == 0x21: writes[fd] = "d"
    elif op == 0x31: writes[ft] = "s"
    elif op == 0x35: writes[ft] = "d"
    elif op == 0x39: reads[ft] = "s"
    elif op == 0x3D: reads[ft] = "d"
    return reads, writes, mtc1


def infer_global_types_from_rom(rom: bytes, fstart: int, size: int) -> dict:
    votes = {}
    reg_hi = {}
    op_type = {
        0x20: "s8", 0x24: "u8", 0x28: "u8",
        0x21: "s16", 0x25: "u16", 0x29: "u16",
        0x23: "s32", 0x2B: "s32",
        0x31: "f32", 0x39: "f32",
        0x35: "f64", 0x3D: "f64",
    }
    for off in range(0, size, 4):
        w = int.from_bytes(rom[fstart + off : fstart + off + 4], "big")
        op = (w >> 26) & 0x3F
        rs = (w >> 21) & 0x1F
        rt = (w >> 16) & 0x1F
        imm = w & 0xFFFF
        simm = imm - 0x10000 if (imm & 0x8000) else imm
        if op == 0x0F and rs == 0 and rt != 0:
            reg_hi[rt] = imm
            continue
        if rs in reg_hi and op in op_type:
            hi = reg_hi[rs]
            cand = ((hi << 16) + simm) & 0xFFFFFFFF
            if (((cand + 0x8000) >> 16) & 0xFFFF) == hi:
                votes.setdefault(cand, {})
                t = op_type[op]
                votes[cand][t] = votes[cand].get(t, 0) + 1
        if op == 0x00 and (w & 0x3F) not in (0x08, 0x18, 0x19, 0x1A, 0x1B, 0x0C, 0x0D):
            reg_hi.pop((w >> 11) & 0x1F, None)
        elif op == 0x03 or (op in (0x01, 0x02, 0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17)):
            reg_hi.clear()
        elif op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E) or op in range(0x20, 0x28):
            reg_hi.pop(rt, None)

    out = {}
    for cand, cnts in votes.items():
        for t in ("f64", "f32", "s32", "s16", "u16", "s8", "u8"):
            if t in cnts:
                out[cand] = t
                break
    return out


_RESIDENT_SIGS_CACHE = None
_MATCHED_PROTOS_CACHE = None


def _norm_c_type_for_m2c(raw_t: str) -> str:
    """Normalize a C type from matched src/matching/*.c into an m2c-safe primitive or pointer."""
    t = re.sub(r"/\*.*?\*/", " ", raw_t, flags=re.S)
    t = re.sub(r"\b(?:const|volatile|register|static|extern|inline)\b", " ", t)
    t = re.sub(r"\s+", " ", t).strip()
    if not t:
        return "s32"
    if "*" in t or "[" in t:
        return "void *"
    # Strip trailing parameter identifier if present (caller already strips it, but be safe)
    mapping = {
        "void": "void",
        "s8": "s8", "signed char": "s8", "char": "s8", "int8_t": "s8",
        "u8": "u8", "unsigned char": "u8", "uint8_t": "u8", "uchar": "u8",
        "s16": "s16", "short": "s16", "signed short": "s16", "short int": "s16", "int16_t": "s16",
        "u16": "u16", "unsigned short": "u16", "unsigned short int": "u16", "uint16_t": "u16",
        "s32": "s32", "int": "s32", "signed": "s32", "signed int": "s32", "long": "s32", "long int": "s32", "int32_t": "s32",
        "u32": "u32", "unsigned": "u32", "unsigned int": "u32", "unsigned long": "u32", "unsigned long int": "u32", "uint32_t": "u32", "size_t": "u32",
        "s64": "s64", "long long": "s64", "signed long long": "s64", "int64_t": "s64",
        "u64": "u64", "unsigned long long": "u64", "uint64_t": "u64",
        "f32": "f32", "float": "f32",
        "f64": "f64", "double": "f64",
    }
    if t in mapping:
        return mapping[t]
    if t.startswith("enum "):
        return "s32"
    if t.startswith("struct ") or t.startswith("union "):
        return None
    # Unknown typedef (could be integer typedef like OSIntMask or struct typedef) — skip to be safe
    return None


def _parse_matched_fn_sig(c_src: str, fn_name: str):
    """Extract (ret_type, params_list) for fn_name from matched C source, or None."""
    # Strip block & line comments for clean signature matching
    clean = re.sub(r"/\*.*?\*/", " ", c_src, flags=re.S)
    clean = re.sub(r"//[^\n]*", "", clean)
    # Match function definition: <ret> <fn_name>(<args>) {
    pat = re.compile(
        r"(?:^|\n)[ \t]*([A-Za-z_][\w\s\*]*?)\b" + re.escape(fn_name) + r"\s*\(([^;{}]*)\)\s*\{",
        re.M,
    )
    for m in pat.finditer(clean):
        ret_raw = m.group(1).strip()
        if re.search(r"\b(?:extern|typedef|return|else)\b", ret_raw):
            continue
        args_raw = m.group(2).strip()
        if "..." in args_raw:
            return None
        ret_t = _norm_c_type_for_m2c(ret_raw)
        if not ret_t:
            return None
        params = []
        if not args_raw:
            # Bare K&R () definition in C means 0 params (in definition, not prototype)
            params = []
        elif args_raw == "void":
            params = []
        else:
            ok = True
            for part in args_raw.split(","):
                part = part.strip()
                if not part:
                    continue
                if "(" in part:  # function pointer param
                    params.append("void *")
                    continue
                # Strip array suffix like arg[]
                if "[" in part:
                    params.append("void *")
                    continue
                if "*" in part:
                    params.append("void *")
                    continue
                # Split type vs param name (last identifier if >=2 tokens)
                toks = part.split()
                if len(toks) >= 2:
                    # Check if full string is a multi-word primitive (e.g. "unsigned int")
                    nt_full = _norm_c_type_for_m2c(part)
                    nt_drop = _norm_c_type_for_m2c(" ".join(toks[:-1]))
                    nt = nt_full if nt_full else nt_drop
                else:
                    nt = _norm_c_type_for_m2c(part)
                if not nt or nt == "void":
                    ok = False
                    break
                params.append(nt)
            if not ok:
                return None
        return ret_t, params
    return None


def harvest_matched_prototypes(decomp_dir: str) -> dict:
    """Harvest ground-truth C prototypes from all matched TUs in config/tu_map.json.
    Returns dict keyed by (section, vma) -> {'name', 'ret', 'ret_proven', 'params', 'decl'}.
    """
    global _MATCHED_PROTOS_CACHE
    if _MATCHED_PROTOS_CACHE is not None:
        return _MATCHED_PROTOS_CACHE
    out = {}
    tu_path = os.path.join(decomp_dir, "config", "tu_map.json")
    fn_path = os.path.join(decomp_dir, "config", "functions.json")
    if not (os.path.exists(tu_path) and os.path.exists(fn_path)):
        _MATCHED_PROTOS_CACHE = out
        return out
    fn_by_sec_vma = {}
    for f in json.load(open(fn_path))["functions"]:
        fn_by_sec_vma[(f["section"], _pi(f["vma"]))] = f["name"]
    tus = json.load(open(tu_path)).get("tus", [])
    file_cache = {}
    for t in tus:
        sec = t.get("section", "")
        vma = _pi(t["text_vma"])
        sz = _pi(t["text_size"])
        src_rel = t.get("src") or os.path.join("src", "matching", t["id"] + ".c")
        src_abs = os.path.join(decomp_dir, src_rel)
        if not os.path.exists(src_abs):
            continue
        if src_abs not in file_cache:
            try:
                file_cache[src_abs] = open(src_abs, errors="ignore").read()
            except OSError:
                file_cache[src_abs] = ""
        c_src = file_cache[src_abs]
        if not c_src:
            continue
        # Check exact VMA function (and any functions inside multi-fn TU span)
        fn_name = fn_by_sec_vma.get((sec, vma))
        if fn_name:
            sig = _parse_matched_fn_sig(c_src, fn_name)
            if sig:
                ret_t, params = sig
                pstr = ", ".join(params) if params else "void"
                out[(sec, vma)] = {
                    "name": fn_name,
                    "ret": ret_t,
                    "ret_proven": True,
                    "params": params,
                    "decl": f"extern {ret_t} {fn_name}({pstr});",
                    "from_matched": True,
                }
    _MATCHED_PROTOS_CACHE = out
    return out


def _cfg_liveness_and_calls(vma: int, words: list, fn_names_map: dict):
    """Compute CFG-aware live-in arg regs ($a0-$a3, $f12/$f14), stack args, and early calls (jal + tail j)."""
    nw = len(words)
    if nw == 0:
        return False, None, set(), {}, 0, []

    writes_v0 = False
    writes_f0 = None

    # 1. Detect prologue stack frame size (addiu $sp, $sp, -N)
    frame_size = 0
    for i in range(min(nw, 16)):
        w = words[i]
        op = (w >> 26) & 0x3F
        rs = (w >> 21) & 0x1F
        rt = (w >> 16) & 0x1F
        if op == 0x09 and rs == 29 and rt == 29:
            imm = w & 0xFFFF
            simm = imm - 0x10000 if (imm & 0x8000) else imm
            if simm < 0:
                frame_size = -simm
                break

    # 2. Detect stack arguments (5+ args at frame_size + 16 + 4*k ($sp)) and return writes
    max_stack_arg_idx = -1
    for i, w in enumerate(words):
        rg, wg, _ = insn_gpr_effects(w)
        rf, wf, _ = insn_fpr_effects(w)
        if 2 in wg:
            writes_v0 = True
        if 0 in wf:
            writes_f0 = "f64" if wf[0] == "d" else "f32"
        op = (w >> 26) & 0x3F
        rs = (w >> 21) & 0x1F
        if rs == 29 and op in (0x20, 0x21, 0x23, 0x24, 0x25, 0x31, 0x35):
            imm = w & 0xFFFF
            simm = imm - 0x10000 if (imm & 0x8000) else imm
            arg_off = simm - frame_size - 16
            if 0 <= arg_off < 48:  # args 5..16
                k = arg_off // 4
                if k > max_stack_arg_idx:
                    max_stack_arg_idx = k
    stack_arg_count = max_stack_arg_idx + 1 if max_stack_arg_idx >= 0 else 0

    # 3. Build basic blocks for backward CFG liveness on $a0..$a3 (4..7) and $f12/$f14
    leaders = {0}
    edges_raw = {}  # idx -> (succs, is_branch_like)
    call_sites = []  # (idx, tgt_vma, is_tail_j)
    for i, w in enumerate(words):
        op = (w >> 26) & 0x3F
        rt = (w >> 16) & 0x1F
        fn = w & 0x3F
        is_cond = (
            op in (0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17)
            or (op == 0x01 and rt in (0, 1, 2, 3, 16, 17, 18, 19))
            or (op == 0x11 and ((w >> 21) & 0x1F) == 8)
        )
        if is_cond:
            imm = w & 0xFFFF
            simm = imm - 0x10000 if (imm & 0x8000) else imm
            tgt_idx = i + 1 + simm
            succs = []
            if 0 <= tgt_idx < nw:
                leaders.add(tgt_idx)
                succs.append(tgt_idx)
            if i + 2 < nw:
                leaders.add(i + 2)
                succs.append(i + 2)
            edges_raw[i] = succs
        elif op == 0x02:  # j
            tgt_vma = ((vma + 4 * i) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            tgt_idx = (tgt_vma - vma) // 4
            if 0 <= tgt_idx < nw:
                leaders.add(tgt_idx)
                edges_raw[i] = [tgt_idx]
            else:
                edges_raw[i] = []
                if tgt_vma in fn_names_map:
                    call_sites.append((i, tgt_vma, True))
            if i + 2 < nw:
                leaders.add(i + 2)
        elif op == 0x03:  # jal
            tgt_vma = ((vma + 4 * i) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            if tgt_vma in fn_names_map:
                call_sites.append((i, tgt_vma, False))
            if i + 2 < nw:
                leaders.add(i + 2)
                edges_raw[i] = [i + 2]
            else:
                edges_raw[i] = []
        elif op == 0x00 and fn == 0x08:  # jr
            edges_raw[i] = []
            if i + 2 < nw:
                leaders.add(i + 2)
        elif op == 0x00 and fn == 0x09:  # jalr
            if i + 2 < nw:
                leaders.add(i + 2)
                edges_raw[i] = [i + 2]
            else:
                edges_raw[i] = []

    sorted_leaders = sorted(leaders)
    leader_to_bb = {ld: bi for bi, ld in enumerate(sorted_leaders)}
    nbb = len(sorted_leaders)
    bb_ranges = []
    bb_succs = [[] for _ in range(nbb)]
    bb_use_g = [set() for _ in range(nbb)]
    bb_def_g = [set() for _ in range(nbb)]
    bb_use_f = [{} for _ in range(nbb)]
    bb_def_f = [set() for _ in range(nbb)]
    bb_calls = [[] for _ in range(nbb)]

    ARG_REGS = {4, 5, 6, 7}
    FARG_REGS = {12, 14}
    CALL_CLOBBER_G = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25}

    call_by_idx = {idx: (tgt, is_tail) for idx, tgt, is_tail in call_sites}

    for bi, start in enumerate(sorted_leaders):
        end = sorted_leaders[bi + 1] if bi + 1 < nbb else nw
        bb_ranges.append((start, end))
        # Find controlling terminator inside [start, end)
        term_idx = None
        for idx in range(start, end):
            if idx in edges_raw:
                term_idx = idx
                break
        if term_idx is not None:
            bb_succs[bi] = [leader_to_bb[s] for s in edges_raw[term_idx] if s in leader_to_bb]
            scan_end = min(end, term_idx + 2)
        else:
            if end < nw and end in leader_to_bb:
                bb_succs[bi] = [leader_to_bb[end]]
            scan_end = end

        def_g = set()
        use_g = set()
        def_f = set()
        use_f = {}
        for idx in range(start, scan_end):
            w = words[idx]
            rg, wg, _ = insn_gpr_effects(w)
            rf, wf, _ = insn_fpr_effects(w)
            for r in rg:
                if r in ARG_REGS and r not in def_g:
                    use_g.add(r)
            for fr, fk in rf.items():
                if fr in FARG_REGS and fr not in def_f:
                    use_f[fr] = "f64" if fk == "d" else "f32"
            if idx in call_by_idx:
                tgt, is_tail = call_by_idx[idx]
                # Delay slot executes BEFORE call takes effect
                ds_wg = set()
                ds_rg = set()
                if idx + 1 < nw:
                    ds_rg, ds_wg, _ = insn_gpr_effects(words[idx + 1])
                    for r in ds_rg:
                        if r in ARG_REGS and r not in (def_g | wg):
                            use_g.add(r)
                bb_calls[bi].append((tgt, set(def_g | wg | ds_wg)))
                def_g |= wg | ds_wg | (CALL_CLOBBER_G if not is_tail else set())
                def_f |= set(wf.keys()) | ({12, 14} if not is_tail else set())
                break  # delay slot handled
            def_g |= wg
            def_f |= set(wf.keys())
        bb_use_g[bi] = use_g
        bb_def_g[bi] = def_g
        bb_use_f[bi] = use_f
        bb_def_f[bi] = def_f

    # Backward dataflow for GPR $a0..$a3 and FPR $f12/$f14
    live_in_g = [set(bb_use_g[bi]) for bi in range(nbb)]
    live_in_f = [dict(bb_use_f[bi]) for bi in range(nbb)]
    for _ in range(min(nbb + 4, 32)):
        changed = False
        for bi in range(nbb - 1, -1, -1):
            out_g = set()
            out_f = {}
            for sb in bb_succs[bi]:
                out_g |= live_in_g[sb]
                for fr, fk in live_in_f[sb].items():
                    if fr not in out_f or fk == "f64":
                        out_f[fr] = fk
            new_g = bb_use_g[bi] | (out_g - bb_def_g[bi])
            new_f = dict(bb_use_f[bi])
            for fr, fk in out_f.items():
                if fr not in bb_def_f[bi] and fr not in new_f:
                    new_f[fr] = fk
            if new_g != live_in_g[bi] or new_f != live_in_f[bi]:
                live_in_g[bi] = new_g
                live_in_f[bi] = new_f
                changed = True
        if not changed:
            break

    # Forward reachability of def_g along paths to each call site (must-define analysis)
    # A register is killed before a call only if it is defined on ALL paths to that call.
    # For simplicity and speed, compute must_def_in per BB:
    all_args = set(ARG_REGS)
    must_def_in = [set() if bi == 0 else set(all_args) for bi in range(nbb)]
    preds = [[] for _ in range(nbb)]
    for bi in range(nbb):
        for sb in bb_succs[bi]:
            preds[sb].append(bi)
    for _ in range(min(nbb + 4, 32)):
        changed = False
        for bi in range(1, nbb):
            if not preds[bi]:
                continue
            inter = set(all_args)
            for pb in preds[bi]:
                inter &= (must_def_in[pb] | (bb_def_g[pb] & all_args))
            if inter != must_def_in[bi]:
                must_def_in[bi] = inter
                changed = True
        if not changed:
            break

    early_calls = []
    for bi in range(nbb):
        if bi != 0 and not preds[bi]:
            continue
        for tgt, local_def in bb_calls[bi]:
            early_calls.append((tgt, must_def_in[bi] | (local_def & all_args)))

    return writes_v0, writes_f0, live_in_g[0], live_in_f[0], stack_arg_count, early_calls


def _infer_sigs_for_funcs(rom: bytes, group: str, func_list, fn_names_map, base_sigs=None, matched_protos=None) -> dict:
    caller_reads = {}
    for vma, sz, _, _, _ in func_list:
        f0 = vma_to_foff(vma, group)
        nw = sz // 4
        words = [int.from_bytes(rom[f0 + 4 * i : f0 + 4 * i + 4], "big") for i in range(nw)]
        for i, w in enumerate(words):
            if (w >> 26) != 0x03:
                continue
            tgt = ((vma + 4 * i) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            if tgt not in fn_names_map:
                continue
            st = caller_reads.setdefault(tgt, {"f32": 0, "f64": 0, "v0": 0, "calls": 0})
            st["calls"] += 1
            f0_live = v0_live = True
            for j in range(i + 2, min(nw, i + 32)):
                wj = words[j]
                rg, wg, _ = insn_gpr_effects(wj)
                rf, wf, _ = insn_fpr_effects(wj)
                if f0_live:
                    if 0 in rf:
                        st["f64" if rf[0] == "d" else "f32"] += 1
                        f0_live = False
                    elif 0 in wf:
                        f0_live = False
                if v0_live:
                    if 2 in rg:
                        st["v0"] += 1
                        v0_live = False
                    elif 2 in wg:
                        v0_live = False
                opj = (wj >> 26) & 0x3F
                if opj in (0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17) or (opj == 0 and (wj & 0x3F) in (0x08, 0x09)):
                    break

    sigs = dict(base_sigs or {})
    matched_protos = matched_protos or {}
    fn_scan = {}
    for vma, sz, nm, _, sec in func_list:
        f0 = vma_to_foff(vma, group)
        nw = sz // 4
        words = [int.from_bytes(rom[f0 + 4 * i : f0 + 4 * i + 4], "big") for i in range(nw)]
        writes_v0, writes_f0, reads_a, reads_f12_14, stack_args, early_calls = _cfg_liveness_and_calls(
            vma, words, fn_names_map
        )

        # If we already have a verified matched C prototype for this (section, vma), use it directly!
        mp = matched_protos.get((sec, vma))
        if mp:
            sigs[vma] = dict(mp)
            fn_scan[vma] = (nm, mp["ret"], True, reads_f12_14, reads_a, early_calls, True)
            continue

        cr = caller_reads.get(vma, {})
        if cr.get("f64", 0) > 0 and writes_f0:
            ret, ret_proven = "f64", True
        elif cr.get("f32", 0) > 0 and writes_f0:
            ret, ret_proven = "f32", True
        elif cr.get("v0", 0) > 0:
            ret, ret_proven = "s32", True
        elif not writes_v0 and not writes_f0 and cr.get("calls", 0) >= 1:
            ret, ret_proven = "void", True
        else:
            ret, ret_proven = (writes_f0 or ("s32" if writes_v0 else "void")), False

        params = []
        if 12 in reads_f12_14 and not stack_args:
            params.append(reads_f12_14[12])
            if 14 in reads_f12_14:
                params.append(reads_f12_14[14])
        elif stack_args > 0:
            params = ["s32"] * (4 + stack_args)
        elif reads_a:
            mx = max(reads_a)
            for r in range(4, mx + 1):
                params.append("s32")
        fn_scan[vma] = (nm, ret, ret_proven, reads_f12_14, reads_a, early_calls, False)
        pstr = ", ".join(params) if params else "void"
        sigs[vma] = {
            "name": nm,
            "ret": ret,
            "ret_proven": ret_proven,
            "params": params,
            "decl": f"extern {ret} {nm}({pstr});",
        }

    # 3 passes of pass-through argument propagation (jal + tail-call j)
    for _ in range(3):
        for vma, (nm, ret, ret_proven, reads_f12_14, reads_a, early_calls, is_matched) in fn_scan.items():
            if is_matched or (12 in reads_f12_14):
                continue
            cur_n = len(sigs[vma]["params"])
            new_n = cur_n
            for tgt, w_before in early_calls:
                csig = sigs.get(tgt)
                if not csig or any(pt in ("f32", "f64") for pt in csig["params"]):
                    continue
                k = min(4, len(csig["params"]))
                for reg_idx in range(k):
                    if (4 + reg_idx) not in w_before:
                        if reg_idx + 1 > new_n:
                            new_n = reg_idx + 1
            if new_n > cur_n:
                params = ["s32"] * new_n
                pstr = ", ".join(params)
                sigs[vma]["params"] = params
                sigs[vma]["decl"] = f"extern {ret} {nm}({pstr});"
    return sigs


def infer_all_abi_signatures(rom: bytes, db: RE2SymDB) -> dict:
    global _RESIDENT_SIGS_CACHE
    matched_protos = harvest_matched_prototypes(db.decomp_dir)
    if _RESIDENT_SIGS_CACHE is None:
        res_vmem, _ = load_group_vmem("ovl01")
        res_funcs = []
        res_names = {}
        fn_cat = json.load(open(os.path.join(db.decomp_dir, "config", "functions.json")))
        for f in fn_cat["functions"]:
            if f["blob"] in ("boot", "ovl01"):
                vma = _pi(f["vma"])
                sz = _pi(f["size"])
                nm = db.fn_names.get(vma) or f["name"]
                res_names[vma] = nm
                res_funcs.append((vma, sz, nm, f["seg"], f["section"]))
        _RESIDENT_SIGS_CACHE = _infer_sigs_for_funcs(
            res_vmem, "ovl01", res_funcs, res_names, matched_protos=matched_protos
        )
    if db.group in ("boot", "ovl01"):
        return dict(_RESIDENT_SIGS_CACHE)
    return _infer_sigs_for_funcs(
        rom, db.group, db.funcs, db.fn_names,
        base_sigs=_RESIDENT_SIGS_CACHE, matched_protos=matched_protos
    )
