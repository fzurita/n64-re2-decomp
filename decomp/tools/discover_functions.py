#!/usr/bin/env python3
"""discover_functions.py — Discover all CPU functions across boot, ovl01, and ovl02..ovl38
and write config/functions.json.
"""
import json
import os
import struct

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SEG_PATH = os.path.join(DECOMP_DIR, "config", "segments.json")
EXT_SEG_DIR = os.path.join(DECOMP_DIR, "extracted", "segments")
OUT_PATH = os.path.join(DECOMP_DIR, "config", "functions.json")

# Known hand-written ASM islands in boot_text (crt0 + libultra ASM)
# We'll mark handwritten ASM functions cleanly after discovery.


def is_valid_insn(w):
    # Basic sanity check for MIPS32/4300 instruction
    op = w >> 26
    if w == 0:
        return True
    if op == 0:
        fn = w & 0x3F
        return fn in (0, 2, 3, 4, 6, 7, 8, 9, 12, 13, 15, 16, 17, 18, 19, 20, 22, 23,
                      24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39,
                      42, 43, 44, 45, 46, 47, 52, 56, 58, 59, 60, 62, 63)
    return op in (1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
                  16, 17, 20, 21, 22, 23, 24, 25, 26, 27,
                  32, 33, 34, 35, 36, 37, 38, 39,
                  40, 41, 42, 43, 44, 45, 46, 47,
                  48, 49, 53, 55, 56, 57, 61, 63)


def _pi(v):
    return int(v, 0) if isinstance(v, str) else int(v)


def discover_in_segment(seg_name, seg_cfg, blob_bytes, blob_vma, all_jal_targets, all_ptr_targets):
    vma_start = _pi(seg_cfg["vma"])
    seg_size = _pi(seg_cfg["size"])
    vma_end = vma_start + seg_size
    off0 = vma_start - blob_vma
    data = blob_bytes[off0 : off0 + seg_size]
    n = seg_size // 4
    words = struct.unpack(f">{n}I", data)

    # 1. Collect internal branch targets so we NEVER split inside a function
    branch_targets = set()
    # Also find jump tables / jr $reg switches!
    for i, w in enumerate(words):
        op = w >> 26
        pc = vma_start + i * 4
        if op in (1, 4, 5, 6, 7, 20, 21, 22, 23) or (op == 17 and ((w >> 21) & 31) == 8):
            imm = w & 0xFFFF
            if imm >= 0x8000:
                imm -= 0x10000
            tgt = pc + 4 + (imm << 2)
            if vma_start <= tgt < vma_end:
                branch_targets.add(tgt)
        elif op == 2:  # J (could be internal jump or tail call)
            tgt = (pc & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            # We'll handle J carefully below

    # 2. Seed function starts from:
    #   a) vma_start
    #   b) JAL targets inside [vma_start, vma_end)
    #   c) Data-table function pointers inside [vma_start, vma_end) (4-byte aligned, valid insn, not branch target)
    #   d) Stack prologues `addiu $sp, $sp, -N` (when not an internal branch target)
    #   e) Instructions right after `jr $ra; <delay>; [nop*]` when the next non-nop is not a branch target
    starts = {vma_start}
    for t in all_jal_targets:
        if vma_start <= t < vma_end and (t & 3) == 0:
            starts.add(t)
    for t in all_ptr_targets:
        if vma_start <= t < vma_end and (t & 3) == 0 and t not in branch_targets:
            idx = (t - vma_start) // 4
            if words[idx] == 0 or not is_valid_insn(words[idx]):
                continue
            # Filter out switch jump-table case labels: only accept a data pointer as a function
            # start if it begins with a stack prologue OR is preceded by jr $ra / alignment nop (NOT internal `j`)!
            is_pro = (words[idx] & 0xFFFF8000) == 0x27BD8000
            prev_term = False
            if idx == 0:
                prev_term = True
            else:
                p1 = words[idx - 1]
                p2 = words[idx - 2] if idx >= 2 else 0
                # Check if preceded by jr $ra + delay (and optional trailing nops)
                k = idx - 1
                while k > 0 and words[k] == 0:
                    k -= 1
                if k >= 1 and words[k - 1] == 0x03E00008:
                    prev_term = True
                elif p2 == 0x03E00008 or p1 == 0x42000018:
                    prev_term = True
                elif (p2 >> 26) == 2:
                    # Tail call J only if target is a known JAL target
                    jt = (vma_start & 0xF0000000) | ((p2 & 0x03FFFFFF) << 2)
                    if jt in all_jal_targets:
                        prev_term = True
            if is_pro or prev_term:
                starts.add(t)

    # Check prologues
    for i, w in enumerate(words):
        pc = vma_start + i * 4
        if (w & 0xFFFF8000) == 0x27BD8000 and pc not in branch_targets:
            if i == 0:
                starts.add(pc)
            else:
                k = i - 1
                while k > 0 and words[k] == 0:
                    k -= 1
                if (k >= 1 and words[k - 1] == 0x03E00008) or words[k] == 0x03E00008 or words[i - 1] == 0x42000018 or (words[i - 1] & 0xFC00003F) == 0x0D:
                    starts.add(pc)
                elif i >= 2 and (words[i - 2] >> 26) == 2:
                    jt = (vma_start & 0xF0000000) | ((words[i - 2] & 0x03FFFFFF) << 2)
                    if jt in all_jal_targets:
                        starts.add(pc)

    # Scan jr $ra boundaries: GCC 2.8.1 often has early-return `jr $ra` inside a function,
    # so only start a new function after `jr $ra; delay; [nop*]` if:
    #   - there is trailing zero padding (alignment to 16 bytes -> TU/function boundary!), OR
    #   - no earlier branch jumps past this `jr $ra` into the next instruction!
    # Let's compute max forward branch target covering each index!
    max_fwd_branch = [0] * (n + 1)
    cur_max = vma_start
    for i, w in enumerate(words):
        pc = vma_start + i * 4
        op = w >> 26
        tgt = None
        if op in (1, 4, 5, 6, 7, 20, 21, 22, 23) or (op == 17 and ((w >> 21) & 31) == 8):
            imm = w & 0xFFFF
            if imm >= 0x8000:
                imm -= 0x10000
            tgt = pc + 4 + (imm << 2)
        elif op == 2:
            t = (pc & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            # Only treat J as internal forward branch if within +0x2000 and not an already-known JAL target
            if pc < t < min(vma_end, pc + 0x2000) and t not in all_jal_targets:
                tgt = t
        if tgt is not None and vma_start <= tgt < vma_end and tgt > cur_max:
            cur_max = tgt
        max_fwd_branch[i] = cur_max

    for i, w in enumerate(words):
        if w == 0x03E00008:  # jr $ra
            # delay slot is i+1
            j = i + 2
            while j < n and words[j] == 0:
                j += 1
            if j >= n:
                continue
            cand = vma_start + j * 4
            if cand in branch_targets:
                continue
            # If no forward branch from before i reaches >= cand, this is a true function end!
            if max_fwd_branch[i] < cand:
                # Also check no backward branch from right after cand jumps back before cand
                # Quick check: scan next 16 insns for backward branch across cand
                crosses_back = False
                for k in range(j, min(n, j + 48)):
                    wk = words[k]
                    opk = wk >> 26
                    if opk in (1, 4, 5, 6, 7, 20, 21, 22, 23) or (opk == 17 and ((wk >> 21) & 31) == 8):
                        imm = wk & 0xFFFF
                        if imm >= 0x8000:
                            imm -= 0x10000
                        t = vma_start + k * 4 + 4 + (imm << 2)
                        if t < cand and t >= vma_start + max(0, i - 256) * 4:
                            crosses_back = True
                            break
                if not crosses_back:
                    starts.add(cand)

    # Sort starts and build function list (strip trailing alignment nops ONLY as padding note, keep exact span so sum == seg_size)
    sorted_starts = sorted(starts)
    funcs = []
    bname = seg_cfg["blob"]
    is_resident = bname in ("boot", "ovl01")
    for idx, s in enumerate(sorted_starts):
        e = sorted_starts[idx + 1] if idx + 1 < len(sorted_starts) else vma_end
        sz = e - s
        if sz <= 0:
            continue
        # Trim trailing zero-nop padding for code_size (but keep span_size = sz)
        i0 = (s - vma_start) // 4
        i1 = (e - vma_start) // 4
        nz = i1
        while nz > i0 + 1 and words[nz - 1] == 0:
            # Keep delay slot nop if preceded by branch/jump/jr
            prev = words[nz - 2]
            pop = prev >> 26
            if prev == 0x03E00008 or pop in (1, 2, 3, 4, 5, 6, 7, 20, 21, 22, 23) or (pop == 0 and (prev & 0x3F) in (8, 9)) or (pop == 17 and ((prev >> 21) & 31) == 8):
                break
            nz -= 1
        code_sz = (nz - i0) * 4
        fname = f"func_{s:08x}" if is_resident else f"{bname}_{s:08x}"
        funcs.append({
            "name": fname,
            "vma": f"0x{s:08x}",
            "size": sz,
            "code_size": code_sz,
            "pad_after": sz - code_sz,
            "seg": seg_name,
            "section": seg_cfg["section"],
            "blob": bname,
        })
    return funcs


def main():
    segs_cfg = json.load(open(SEG_PATH))
    segs = segs_cfg["segments"]

    # Load all extracted segment blobs
    blobs = {}
    for bname in segs_cfg["blobs"]:
        blobs[bname] = open(os.path.join(EXT_SEG_DIR, f"{bname}.bin"), "rb").read()

    # Pass 1: collect ALL JAL targets across resident code (boot + ovl01) AND per-overlay JAL targets + data pointers
    res_jals = set()
    res_ptrs = set()
    per_blob_jals = {b: set() for b in segs_cfg["blobs"]}
    per_blob_ptrs = {b: set() for b in segs_cfg["blobs"]}

    for sname, scfg in segs.items():
        bname = scfg["blob"]
        bvma = _pi(segs_cfg["blobs"][bname]["vma"])
        svma = _pi(scfg["vma"])
        ssz = _pi(scfg["size"])
        data = blobs[bname][svma - bvma : svma - bvma + ssz]
        words = struct.unpack(f">{ssz // 4}I", data)
        if scfg["kind"] == "text":
            for i, w in enumerate(words):
                if (w >> 26) == 3:  # JAL
                    tgt = 0x80000000 | ((w & 0x03FFFFFF) << 2)
                    if bname in ("boot", "ovl01"):
                        res_jals.add(tgt)
                    else:
                        per_blob_jals[bname].add(tgt)
                        res_jals.add(tgt)
        else:
            # Data/rodata pointer scan for function pointers (and jump tables — filter jump tables later via branch_targets!)
            for w in words:
                if (w & 0xFF000003) == 0x80000000 and 0x80000480 <= w < 0x80190000:
                    if bname in ("boot", "ovl01"):
                        res_ptrs.add(w)
                    else:
                        per_blob_ptrs[bname].add(w)

    all_funcs = []
    by_seg = {}
    for sname in segs_cfg["segment_order"]:
        scfg = segs[sname]
        if scfg["kind"] != "text":
            continue
        bname = scfg["blob"]
        bvma = _pi(segs_cfg["blobs"][bname]["vma"])
        jals = res_jals if bname in ("boot", "ovl01") else per_blob_jals[bname]
        ptrs = res_ptrs if bname in ("boot", "ovl01") else per_blob_ptrs[bname]
        fns = discover_in_segment(sname, scfg, blobs[bname], bvma, jals, ptrs)
        all_funcs.extend(fns)
        by_seg[sname] = len(fns)

    out = {
        "total_functions": len(all_funcs),
        "total_text_bytes": sum(f["size"] for f in all_funcs),
        "by_segment": by_seg,
        "functions": all_funcs,
    }
    with open(OUT_PATH, "w") as f:
        json.dump(out, f, indent=2)

    print(f"Discovered {len(all_funcs)} functions ({out['total_text_bytes']:,} bytes .text) across {len(by_seg)} text segments:")
    for sn, cnt in list(by_seg.items())[:12]:
        print(f"  {sn:16s}: {cnt:4d} functions ({segs[sn]['size']:6d} B)")
    if len(by_seg) > 12:
        rest_fns = sum(cnt for sn, cnt in list(by_seg.items())[12:])
        rest_b = sum(segs[sn]["size"] for sn in list(by_seg.keys())[12:])
        print(f"  ... ({len(by_seg)-12} more overlay segments): {rest_fns:4d} functions ({rest_b:,} B)")


if __name__ == "__main__":
    main()
