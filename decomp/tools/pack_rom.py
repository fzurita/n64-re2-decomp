#!/usr/bin/env python3
"""pack_rom.py — Standalone N64 .z64 ROM Assembler for Resident Evil 2 (USA) (Rev A).

Synthesizes all 67,108,864 bytes from:
  1. Extracted header.bin (0x0..0x40) + ipl3.bin (0x40..0x1000)
  2. Linked build/bin/boot.bin (ROM 0x1000..0x14420)
  3. Linked build/bin/ovl01..ovl38.bin compressed with zlib 1.0.4 (level=9, wbits=14, memLevel=8)
  4. Slot-2 sparse diff tables (entries 39..66) generated from build/bin/ovlNN.bin vs build/bin/ovlNN_slot2.bin
  5. Extracted rom_tail.bin (ROM 0x0c8624..0x4000000)
"""
import argparse
import concurrent.futures
import json
import os
import struct
import subprocess
import tempfile

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SEG_PATH = os.path.join(DECOMP_DIR, "config", "segments.json")
EXT_DIR = os.path.join(DECOMP_DIR, "extracted")
BIN_DIR = os.path.join(DECOMP_DIR, "build", "bin")


def _compress_one(args):
    z104, bname, bin_path, out_path = args
    subprocess.run([z104, bin_path, out_path], check=True)
    return bname, open(out_path, "rb").read()


def compute_sparse_diff(slot1: bytes, slot2: bytes) -> bytes:
    assert len(slot1) == len(slot2), f"Slot size mismatch: {len(slot1)} vs {len(slot2)}"
    out = bytearray()
    prev = 0
    for i, (b1, b2) in enumerate(zip(slot1, slot2)):
        if b1 != b2:
            delta = i - prev
            if delta > 0xFFFF:
                raise RuntimeError(f"Sparse diff delta overflow {delta} at offset 0x{i:x}")
            out += struct.pack(">HBB", delta, b2, 0)
            prev = i
    return bytes(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--z104", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("-j", "--jobs", type=int, default=4)
    args = ap.parse_args()

    segs_cfg = json.load(open(SEG_PATH))
    header = open(os.path.join(EXT_DIR, "boot", "header.bin"), "rb").read()
    ipl3 = open(os.path.join(EXT_DIR, "boot", "ipl3.bin"), "rb").read()
    boot_bin = open(os.path.join(BIN_DIR, "boot.bin"), "rb").read()
    tail_bin = open(os.path.join(EXT_DIR, "assets", "rom_tail.bin"), "rb").read()

    # Compress all non-boot blobs in parallel
    ovl_names = [b for b in segs_cfg["blobs"] if b != "boot"]
    comp_blobs = {}
    with tempfile.TemporaryDirectory() as td:
        tasks = [
            (args.z104, bn, os.path.join(BIN_DIR, f"{bn}.bin"), os.path.join(td, f"{bn}.z"))
            for bn in ovl_names
        ]
        with concurrent.futures.ProcessPoolExecutor(max_workers=max(1, args.jobs)) as ex:
            for bn, cdata in ex.map(_compress_one, tasks):
                comp_blobs[bn] = cdata

    # Compute all 28 slot-2 sparse diffs
    reloc_blobs = {}
    for rel_info in segs_cfg["reloc_entries"]:
        src = rel_info["src_blob"]
        s1 = open(os.path.join(BIN_DIR, f"{src}.bin"), "rb").read()
        s2 = open(os.path.join(BIN_DIR, f"{src}_slot2.bin"), "rb").read()
        reloc_blobs[rel_info["entry_idx"]] = compute_sparse_diff(s1, s2)

    # Assemble ROM
    rom = bytearray()
    rom += header
    rom += ipl3
    assert len(rom) == 0x1000
    rom += boot_bin
    assert len(rom) == 0x14420, f"boot end 0x{len(rom):x} != 0x14420"

    # Write overlays 1..38 in entry order (2-byte aligned with 0x00 pad)
    for bname in ovl_names:
        binfo = segs_cfg["blobs"][bname]
        if len(rom) & 1:
            rom.append(0)
        exp_off = int(binfo["rom_off"], 0)
        if len(rom) != exp_off:
            raise RuntimeError(f"{bname} ROM offset 0x{len(rom):x} != expected 0x{exp_off:x}")
        cd = comp_blobs[bname]
        if len(cd) != int(binfo["comp_size"], 0):
            raise RuntimeError(f"{bname} comp size 0x{len(cd):x} != expected 0x{int(binfo['comp_size'], 0):x}")
        rom += cd

    # Write reloc tables 39..66
    for rel_info in segs_cfg["reloc_entries"]:
        if len(rom) & 1:
            rom.append(0)
        exp_off = int(rel_info["rom_off"], 0)
        if len(rom) != exp_off:
            raise RuntimeError(f"reloc {rel_info['entry_idx']} ROM offset 0x{len(rom):x} != 0x{exp_off:x}")
        rd = reloc_blobs[rel_info["entry_idx"]]
        if len(rd) != int(rel_info["size"], 0):
            raise RuntimeError(f"reloc {rel_info['entry_idx']} size 0x{len(rd):x} != 0x{int(rel_info['size'], 0):x}")
        rom += rd

    tail_off = int(segs_cfg["rom_tail_off"], 0)
    assert len(rom) == tail_off, f"ROM tail offset 0x{len(rom):x} != 0x{tail_off:x}"
    rom += tail_bin

    os.makedirs(os.path.dirname(os.path.abspath(args.out)), exist_ok=True)
    with open(args.out, "wb") as f:
        f.write(rom)
    print(f"pack_rom: wrote {args.out} ({len(rom):,} bytes)")


if __name__ == "__main__":
    main()
