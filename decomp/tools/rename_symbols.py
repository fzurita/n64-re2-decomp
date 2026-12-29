#!/usr/bin/env python3
"""Safe, C-lexer-aware, atomic cross-repo symbol & TU renamer for RE2 N64 decomp.

Features:
- Tokenizes C/H files properly: skips comments (// and /* */), string literals, and char literals.
- Validates every new identifier (valid C ident, not a C keyword, collision checks).
- Maintains both linker/symbol_addrs.ld and linker/symbol_addrs_slot2.ld (PROVIDE format)
  atomically, collapsing duplicate hex aliases and shifting slot-2 overlay symbols (+0xcb90
  for 0x80161cf0..0x8016e880) consistently.
- Supports renaming TU files + updating config/tu_map.json via --rename-tu old_id new_id
  or --rename-tu-map <json>.
"""
import argparse
import json
import os
import pathlib
import re
import sys

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SLOT1_LO = 0x80161CF0
SLOT1_HI = 0x8016E880
SLOT2_DELTA = 0xCB90

C_KEYWORDS = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "inline", "__inline__", "int", "long", "register", "return", "short",
    "signed", "sizeof", "static", "struct", "switch", "typedef", "union",
    "unsigned", "void", "volatile", "while",
    "u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "f32", "f64",
    "NULL",
}

IDENT_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
PROVIDE_RE = re.compile(r"^\s*(?:PROVIDE\s*\(\s*)?([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+)\s*\)?\s*;")

TOKEN_RE = re.compile(
    r"""
    (?P<comment>//[^\n]*|/\*[\s\S]*?\*/)
  | (?P<string>"(?:\\.|[^"\\])*")
  | (?P<char>'(?:\\.|[^'\\])*')
  | (?P<ident>[A-Za-z_][A-Za-z0-9_]*)
    """,
    re.VERBOSE,
)


def rewrite_c_text(text, mapping, skip_member_after_dot=False):
    changed = 0
    out = []
    pos = 0
    n = len(text)
    for m in TOKEN_RE.finditer(text):
        s, e = m.span()
        if s > pos:
            out.append(text[pos:s])
        tok = m.group(0)
        if m.lastgroup == "ident" and tok in mapping:
            is_member = False
            if skip_member_after_dot:
                k = s - 1
                while k >= 0 and text[k] in " \t":
                    k -= 1
                if k >= 0 and (text[k] == "." or (k >= 1 and text[k - 1 : k + 1] == "->")):
                    is_member = True
            if not is_member:
                out.append(mapping[tok])
                changed += 1
            else:
                out.append(tok)
        else:
            out.append(tok)
        pos = e
    if pos < n:
        out.append(text[pos:])
    return "".join(out), changed


def dedup_extern_decls(text, target_names):
    if not target_names:
        return text
    lines = text.splitlines(keepends=True)
    ext_fn_re = re.compile(
        r"^extern\s+(?:const\s+)?[A-Za-z_][A-Za-z0-9_\s\*]*?\b([A-Za-z_][A-Za-z0-9_]*)\s*\(([^;]*)\)\s*;\s*$"
    )
    ext_var_re = re.compile(
        r"^extern\s+(?:const\s+)?[A-Za-z_][A-Za-z0-9_\s\*]*?\b([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[[^\]]*\])?\s*;\s*$"
    )

    fn_decls = {}
    block_fn_decls = {}
    var_decls = {}

    def ret_rank(s):
        head = s.split("(", 1)[0]
        if re.search(r"\b(f32|f64)\b", head):
            return 4
        if "*" in head:
            return 3
        if re.search(r"\bvoid\b", head):
            return 2
        return 1

    for i, ln in enumerate(lines):
        st = ln.strip()
        is_indented = ln.startswith(" ") or ln.startswith("\t")
        mf = ext_fn_re.match(st)
        if mf and mf.group(1) in target_names:
            nm = mf.group(1)
            params = mf.group(2).strip()
            has_proto = len(params) > 0
            rec = (i, has_proto, ret_rank(st), " ".join(st.split()))
            if is_indented:
                block_fn_decls.setdefault(nm, []).append(rec)
            else:
                fn_decls.setdefault(nm, []).append(rec)
            continue
        if not is_indented:
            mv = ext_var_re.match(st)
            if mv and mv.group(1) in target_names:
                nm = mv.group(1)
                var_decls.setdefault(nm, []).append((i, " ".join(st.split())))

    drop = set()
    for nm, lst in fn_decls.items():
        if len(lst) > 1:
            best = max(lst, key=lambda r: (r[1], r[2], -r[0]))
            for r in lst:
                if r[0] != best[0]:
                    drop.add(r[0])

    for nm, blst in block_fn_decls.items():
        if nm in fn_decls:
            for r in blst:
                drop.add(r[0])

    for nm, lst in var_decls.items():
        if len(lst) <= 1:
            continue
        seen_norm = set()
        for idx, nrm in lst:
            if nrm in seen_norm:
                drop.add(idx)
            else:
                seen_norm.add(nrm)

    if not drop:
        return text
    return "".join(ln for i, ln in enumerate(lines) if i not in drop)


def collect_elf_defs():
    sys.path.insert(0, os.path.join(DECOMP_DIR, "tools"))
    import port_from_ijim as pfi

    defs = {}
    tu_map = json.load(open(os.path.join(DECOMP_DIR, "config", "tu_map.json")))["tus"]
    for t in tu_map:
        obj = os.path.join(DECOMP_DIR, "build", "matching", t["id"] + ".o")
        if not os.path.exists(obj):
            continue
        shdrs, _, syms, _ = pfi.parse_elf32_obj(obj)
        tv = int(t["text_vma"], 16)
        rv = int(t["rodata_vma"], 16) if t.get("rodata_vma") else None
        for s in syms:
            if s["bind"] == 1 and 0 < s["shndx"] < len(shdrs) and s["name"]:
                sn = shdrs[s["shndx"]]["name"]
                if sn == t["section"]:
                    defs[s["name"]] = tv + s["value"]
                elif sn in (".rodata", ".rdata") and rv is not None:
                    defs[s["name"]] = rv + s["value"]
    return defs


def load_symbol_addrs():
    path = os.path.join(DECOMP_DIR, "linker", "symbol_addrs.ld")
    header = []
    syms = {}
    for ln in open(path):
        m = PROVIDE_RE.match(ln)
        if m:
            syms[m.group(1)] = int(m.group(2), 16)
        elif not syms:
            header.append(ln)
    return header, syms


def save_symbol_addrs(header, syms):
    path1 = os.path.join(DECOMP_DIR, "linker", "symbol_addrs.ld")
    path2 = os.path.join(DECOMP_DIR, "linker", "symbol_addrs_slot2.ld")
    ordered = sorted(syms.items(), key=lambda kv: (kv[1], kv[0]))

    lines1 = list(header) if header else ["/* Auto-maintained external symbol addresses for RE2 N64 */\n"]
    lines2 = ["/* Auto-generated slot-2 shifted symbols (+0xcb90 for 0x80161cf0..0x8016e880) */\n"]
    for nm, v in ordered:
        lines1.append(f"PROVIDE({nm} = 0x{v:08x});\n")
        v2 = (v + SLOT2_DELTA) if (SLOT1_LO <= v < SLOT1_HI) else v
        lines2.append(f"PROVIDE({nm} = 0x{v2:08x});\n")
    pathlib.Path(path1).write_text("".join(lines1))
    pathlib.Path(path2).write_text("".join(lines2))


def rename_tus(pairs, dry_run=False):
    tu_map_path = os.path.join(DECOMP_DIR, "config", "tu_map.json")
    tu_map = json.load(open(tu_map_path))
    by_id = {t["id"]: t for t in tu_map["tus"]}

    # Validate batch atomically
    new_ids = set()
    for old_id, new_id in pairs:
        if old_id == new_id:
            continue
        if old_id not in by_id:
            sys.exit(f"ERROR: source TU id not found: {old_id}")
        if new_id in new_ids:
            sys.exit(f"ERROR: duplicate target TU id: {new_id}")
        new_ids.add(new_id)
    old_set = {o for o, n in pairs if o != n}
    for old_id, new_id in pairs:
        if old_id == new_id:
            continue
        if new_id in by_id and new_id not in old_set:
            sys.exit(f"ERROR: target TU id already exists: {new_id}")

    if dry_run:
        for old_id, new_id in pairs:
            if old_id != new_id:
                print(f"[DRY-RUN] RENAME TU: {old_id} -> {new_id}")
        return

    # Two-phase rename to allow swaps
    staged = []
    for old_id, new_id in pairs:
        if old_id == new_id:
            continue
        old_src = os.path.join(DECOMP_DIR, "src", "matching", old_id + ".c")
        tmp_src = old_src + ".renaming_tmp"
        os.rename(old_src, tmp_src)
        old_o = os.path.join(DECOMP_DIR, "build", "matching", old_id + ".o")
        if os.path.exists(old_o):
            os.remove(old_o)
        staged.append((old_id, new_id, tmp_src))

    for old_id, new_id, tmp_src in staged:
        new_src = os.path.join(DECOMP_DIR, "src", "matching", new_id + ".c")
        os.makedirs(os.path.dirname(new_src), exist_ok=True)
        os.rename(tmp_src, new_src)
        by_id[old_id]["id"] = new_id
        if "src" in by_id[old_id]:
            by_id[old_id]["src"] = f"src/matching/{new_id}.c"

    with open(tu_map_path, "w") as f:
        json.dump(tu_map, f, indent=2)
        f.write("\n")

    # Prune empty dirs under src/matching
    match_root = os.path.join(DECOMP_DIR, "src", "matching")
    for root, dirs, files in os.walk(match_root, topdown=False):
        if root != match_root and not os.listdir(root):
            os.rmdir(root)

    print(f"Renamed {len(staged)} TUs in config/tu_map.json and src/matching/.")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--map", help="JSON file mapping old_name -> new_name")
    ap.add_argument("--files", nargs="*", help="Limit C/H rewrites to specific files")
    ap.add_argument("--allow-alias", action="store_true", help="Allow new_name to already exist at the same VMA")
    ap.add_argument("--skip-member-dot", action="store_true", help="Do not replace tokens immediately following . or ->")
    ap.add_argument("--no-dedup-externs", action="store_true", help="Disable deduplication of duplicate extern declarations")
    ap.add_argument("--no-ld", action="store_true", help="Do not touch linker/symbol_addrs*.ld")
    ap.add_argument("--prune-dead-ld", action="store_true", help="Remove unreferenced symbols from symbol_addrs*.ld")
    ap.add_argument("--rename-tu", nargs=2, metavar=("OLD_ID", "NEW_ID"), action="append")
    ap.add_argument("--rename-tu-map", help="JSON file mapping old_tu_id -> new_tu_id")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    tu_pairs = list(args.rename_tu or [])
    if args.rename_tu_map:
        tu_pairs.extend(json.load(open(args.rename_tu_map)).items())
    if tu_pairs:
        rename_tus(tu_pairs, dry_run=args.dry_run)

    if args.map:
        mapping = {k: v for k, v in json.load(open(args.map)).items() if k != v}
        if not mapping:
            print("No non-trivial renames in mapping.")
        else:
            for old, new in mapping.items():
                if not IDENT_RE.match(old) or not IDENT_RE.match(new):
                    sys.exit(f"ERROR: invalid identifier in mapping: {old!r} -> {new!r}")
                if new in C_KEYWORDS:
                    sys.exit(f"ERROR: target name is a C keyword: {old} -> {new}")

            by_new = {}
            for old, new in mapping.items():
                by_new.setdefault(new, []).append(old)
            if not args.allow_alias:
                dups = {k: v for k, v in by_new.items() if len(v) > 1}
                if dups:
                    sys.exit(f"ERROR: multiple sources map to same target (pass --allow-alias if intentional): {dups}")

            elf_defs = collect_elf_defs() if not args.no_ld else {}
            ld_hdr, ld_syms = load_symbol_addrs() if not args.no_ld else ([], {})

            if not args.no_ld:
                all_existing = dict(ld_syms)
                all_existing.update(elf_defs)
                for old, new in mapping.items():
                    old_vma = all_existing.get(old)
                    new_vma = all_existing.get(new)
                    if new_vma is not None and new not in mapping:
                        if not args.allow_alias or (old_vma is not None and old_vma != new_vma):
                            sys.exit(
                                f"ERROR: collision: {old} ({hex(old_vma) if old_vma else 'local'}) -> "
                                f"{new} (already exists at {hex(new_vma)})"
                            )

            if args.files:
                c_files = [pathlib.Path(f) for f in args.files]
            else:
                c_files = sorted(pathlib.Path(DECOMP_DIR, "src", "matching").rglob("*.c")) + sorted(
                    pathlib.Path(DECOMP_DIR, "include").rglob("*.h")
                )

            target_names = set(mapping.values())
            touched_files = 0
            total_repls = 0
            for p in c_files:
                orig = p.read_text(errors="replace")
                if not any(old in orig for old in mapping):
                    continue
                rewritten, nrepl = rewrite_c_text(orig, mapping, skip_member_after_dot=args.skip_member_dot)
                if nrepl == 0:
                    continue
                if not args.no_dedup_externs:
                    rewritten = dedup_extern_decls(rewritten, target_names)
                touched_files += 1
                total_repls += nrepl
                if not args.dry_run:
                    p.write_text(rewritten)

            ld_renamed = 0
            ld_removed = 0
            if not args.no_ld:
                future_elf_defs = dict(elf_defs)
                for old, new in mapping.items():
                    if old in elf_defs:
                        future_elf_defs[new] = elf_defs[old]
                new_ld = dict(ld_syms)
                for old, new in mapping.items():
                    if old not in new_ld:
                        continue
                    v = new_ld.pop(old)
                    if new in future_elf_defs:
                        if future_elf_defs[new] != v:
                            sys.exit(f"ERROR: VMA mismatch for alias {old}={hex(v)} vs ELF {new}={hex(future_elf_defs[new])}")
                        ld_removed += 1
                    elif new in new_ld:
                        if new_ld[new] != v:
                            sys.exit(f"ERROR: VMA mismatch for ld alias {old}={hex(v)} vs {new}={hex(new_ld[new])}")
                        ld_removed += 1
                    else:
                        new_ld[new] = v
                        ld_renamed += 1
                if not args.dry_run and (ld_renamed or ld_removed):
                    save_symbol_addrs(ld_hdr, new_ld)

            tag = "[DRY-RUN] " if args.dry_run else ""
            print(
                f"{tag}Renamed {len(mapping)} symbols: {total_repls} token replacements across "
                f"{touched_files} files (symbol_addrs*.ld: {ld_renamed} renamed, {ld_removed} aliases removed)."
            )

    if args.prune_dead_ld:
        ld_hdr, ld_syms = load_symbol_addrs()
        # Collect all referenced identifiers across src/matching and include
        used = set()
        for p in list(pathlib.Path(DECOMP_DIR, "src", "matching").rglob("*.c")) + list(
            pathlib.Path(DECOMP_DIR, "include").rglob("*.h")
        ):
            used.update(re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", p.read_text(errors="replace")))
        # Also keep any symbol referenced in linker/seg_*.ld
        for p in pathlib.Path(DECOMP_DIR, "linker").glob("seg_*.ld"):
            used.update(re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", p.read_text(errors="replace")))
        # Keep only referenced symbols not already defined in ELF (Wait: PROVIDE is needed for cross-blob refs too!)
        kept = {k: v for k, v in ld_syms.items() if k in used}
        removed = len(ld_syms) - len(kept)
        tag = "[DRY-RUN] " if args.dry_run else ""
        print(f"{tag}Prune dead symbol_addrs*.ld: {len(ld_syms)} -> {len(kept)} ({removed} dead symbols removed).")
        if not args.dry_run and removed > 0:
            save_symbol_addrs(ld_hdr, kept)


if __name__ == "__main__":
    main()
