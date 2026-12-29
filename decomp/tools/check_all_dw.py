#!/usr/bin/env python3
"""Fast checker across all compiled matching .o files in config/tu_map.json."""
import json
import os
import struct
import sys

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXT_SEG_DIR = os.path.join(DECOMP_DIR, "extracted", "segments")
sys.path.insert(0, os.path.join(DECOMP_DIR, "tools"))
import port_from_ijim as pfi


def main():
    segs_cfg = json.load(open(os.path.join(DECOMP_DIR, "config", "segments.json")))
    segs = segs_cfg["segments"]
    sec_to_seg = {v["section"]: k for k, v in segs.items()}
    tu_map = json.load(open(os.path.join(DECOMP_DIR, "config", "tu_map.json")))["tus"]

    blob_cache = {}
    bad = 0
    for t in tu_map:
        obj = os.path.join(DECOMP_DIR, "build", "matching", t["id"] + ".o")
        if not os.path.exists(obj):
            print(f"MISSING_O: {t['id']}")
            bad += 1
            continue
        shdrs, by_name, syms, rels = pfi.parse_elf32_obj(obj)
        tb = by_name[t["section"]]["data"]
        ev, es = int(t["text_vma"], 16), t["text_size"]
        ro = by_name.get(".rodata", {}).get("sh_size", 0) or by_name.get(".rdata", {}).get("sh_size", 0)
        if len(tb) != es or ro != t.get("rodata_size", 0):
            print(f"SIZE_DIFF: {t['id']} text={len(tb)}/{es} ro={ro}/{t.get('rodata_size', 0)}")
            bad += 1
            continue
        sname = sec_to_seg[t["section"]]
        bname = segs[sname]["blob"]
        if bname not in blob_cache:
            blob_cache[bname] = open(os.path.join(EXT_SEG_DIR, f"{bname}.bin"), "rb").read()
        bvma = int(segs_cfg["blobs"][bname]["vma"], 0)
        off = ev - bvma
        ref = blob_cache[bname][off : off + es]
        masks = pfi.build_reloc_mask(len(tb), rels.get(t["section"], []))
        diffs = [
            i * 4
            for i, (a, b, m) in enumerate(
                zip(struct.unpack(f">{es // 4}I", ref), struct.unpack(f">{es // 4}I", tb), masks)
            )
            if (a & m) != (b & m)
        ]
        if diffs:
            print(f"DW={len(diffs):3d} in {t['id']} @ 0x{ev:08x}")
            bad += 1
    if bad == 0:
        print(f"ALL {len(tu_map)} TUs: 0 diffs (100% exact match!)")
    else:
        print(f"Total mismatched TUs: {bad}")
        sys.exit(1)


if __name__ == "__main__":
    main()
