#!/usr/bin/env python3
"""extract_assets.py — Extract boot, decompressed overlays, slot-2 binaries, tail assets,
and residual ASM stubs from the user's retail Resident Evil 2 (USA) (Rev A).z64.
"""
import argparse
import json
import os
import struct
import zlib

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEFAULT_ROM = os.path.join(os.path.dirname(DECOMP_DIR), "Resident Evil 2 (USA) (Rev A).z64")
SEG_PATH = os.path.join(DECOMP_DIR, "config", "segments.json")
MANIFEST_PATH = os.path.join(DECOMP_DIR, "config", "rom_extract_manifest.json")
EXT_DIR = os.path.join(DECOMP_DIR, "extracted")


def write_bytes_if_changed(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    if os.path.exists(path):
        with open(path, "rb") as f:
            if f.read() == data:
                return False
    with open(path, "wb") as f:
        f.write(data)
    return True


def write_text_if_changed(path, text):
    return write_bytes_if_changed(path, text.encode("utf-8"))


def emit_asm_stub(mod, raw_bytes):
    sec = mod["section"]
    kind = mod["kind"]
    vma = int(mod["vma"], 16)
    lines = [
        f"/* Auto-extracted residual {mod['id']} @ 0x{vma:08x} ({len(raw_bytes)} B) */",
        f'.section {sec}, "{"ax" if kind == "text" else "aw"}", @progbits',
        ".balign 4",
    ]
    for sym in mod.get("symbols", []):
        off, name, stype, _sz = sym
        if off == 0:
            lines.append(f".globl {name}")
            if stype == "FUNC":
                lines.append(f".type {name}, @function")
            lines.append(f"{name}:")
    # Emit as .word for 4-byte aligned chunks, .byte for remainder
    n = len(raw_bytes)
    i = 0
    if (vma & 3) == 0 and (n & 3) == 0:
        words = struct.unpack(f">{n // 4}I", raw_bytes)
        for j in range(0, len(words), 8):
            chunk = ", ".join(f"0x{w:08x}" for w in words[j : j + 8])
            lines.append(f"    .word {chunk}")
    else:
        for j in range(0, n, 16):
            chunk = ", ".join(f"0x{b:02x}" for b in raw_bytes[j : j + 16])
            lines.append(f"    .byte {chunk}")
    lines.append("")
    return "\n".join(lines)


def extract_base(rom_path):
    with open(rom_path, "rb") as f:
        rom = f.read()
    segs_cfg = json.load(open(SEG_PATH))

    # 1. Header, IPL3, ROM tail
    write_bytes_if_changed(os.path.join(EXT_DIR, "boot", "header.bin"), rom[0x0:0x40])
    write_bytes_if_changed(os.path.join(EXT_DIR, "boot", "ipl3.bin"), rom[0x40:0x1000])
    tail_off = int(segs_cfg["rom_tail_off"], 0)
    tail_path = os.path.join(EXT_DIR, "assets", "rom_tail.bin")
    if not os.path.exists(tail_path) or os.path.getsize(tail_path) != len(rom) - tail_off:
        os.makedirs(os.path.dirname(tail_path), exist_ok=True)
        with open(tail_path, "wb") as f:
            f.write(rom[tail_off:])

    # 2. Boot segment
    boot_info = segs_cfg["blobs"]["boot"]
    b_off = int(boot_info["rom_off"], 0)
    b_sz = int(boot_info["raw_size"], 0)
    write_bytes_if_changed(os.path.join(EXT_DIR, "segments", "boot.bin"), rom[b_off : b_off + b_sz])

    # 3. Decompressed overlays 1..38 + slot-2 pre-patched overlays 11..38
    dec_map = {}
    for bname, binfo in segs_cfg["blobs"].items():
        if bname == "boot":
            continue
        r_off = int(binfo["rom_off"], 0)
        c_sz = int(binfo["comp_size"], 0)
        dec = zlib.decompress(rom[r_off : r_off + c_sz])
        assert len(dec) == int(binfo["raw_size"], 0), f"{bname} size mismatch"
        dec_map[bname] = dec
        write_bytes_if_changed(os.path.join(EXT_DIR, "segments", f"{bname}.bin"), dec)

    for rel_info in segs_cfg["reloc_entries"]:
        src_name = rel_info["src_blob"]
        r_off = int(rel_info["rom_off"], 0)
        c_sz = int(rel_info["size"], 0)
        rel_bytes = rom[r_off : r_off + c_sz]
        # Apply sparse diff to produce exact slot-2 reference binary
        buf = bytearray(dec_map[src_name])
        pos = 0
        for off in range(0, len(rel_bytes), 4):
            delta, new_b, pad = struct.unpack(">HBB", rel_bytes[off : off + 4])
            assert pad == 0
            pos += delta
            buf[pos] = new_b
        write_bytes_if_changed(os.path.join(EXT_DIR, "segments", f"{src_name}_slot2.bin"), bytes(buf))


def extract_code_stubs():
    manifest = json.load(open(MANIFEST_PATH))
    seg_cache = {}
    written = 0
    for mod in manifest["modules"]:
        blob_name = mod["blob"]
        if blob_name not in seg_cache:
            seg_cache[blob_name] = open(os.path.join(EXT_DIR, "segments", f"{blob_name}.bin"), "rb").read()
        blob = seg_cache[blob_name]
        off = mod["blob_off"]
        sz = mod["size"]
        raw = blob[off : off + sz]
        assert len(raw) == sz, f"Short read for {mod['id']}"
        s_path = os.path.join(EXT_DIR, "code", mod["id"] + ".s")
        if write_text_if_changed(s_path, emit_asm_stub(mod, raw)):
            written += 1
    print(f"extract_assets: {len(manifest['modules'])} residual stubs ({written} updated)")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--rom", default=DEFAULT_ROM)
    ap.add_argument("--code-only", action="store_true")
    args = ap.parse_args()

    if not args.code_only:
        extract_base(args.rom)
    if os.path.exists(MANIFEST_PATH):
        extract_code_stubs()


if __name__ == "__main__":
    main()
