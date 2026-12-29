#!/usr/bin/env python3
"""Compute live naming & cleanup campaign metrics for RE2 N64 and persist config/naming_progress.json."""
import argparse
import json
import os
import pathlib
import re
import sys

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(DECOMP_DIR, "tools"))
sys.path.insert(0, os.path.join(DECOMP_DIR, "tools", "matching_kit"))
import port_from_ijim as pfi
import decomp_audit

HEX_FUNC_RE = re.compile(r"^(?:func_[0-9a-fA-F]{8}|ovl[0-9]{2}_(?:func_)?[0-9a-fA-F]{8})$")
HEX_D_RE = re.compile(r"^(?:ovl[0-9]{2}_)?D_[0-9a-fA-F]{8}(?:_\d+)?$")
HEX_GRO_RE = re.compile(r"\bg_ro_[0-9a-fA-F]{8}\b")
ANON_FILE_RE = re.compile(
    r"(?:(?:^|/)boot_app_\d+|(?:^|/)ovl01_mod_\d+|(?:^|/)ovl01_text2_\d+|(?:^|/)ovl[0-9]{2}_mod_\d+|(?:^|/)ovl[0-9]{2}/ovl[0-9]{2}$|80[01][0-9a-f]{5})"
)
UNK_TYPEDEF_RE = re.compile(
    r"^(?:Unk|M2cAuto|Struct|Sub|Arg|Sp|Entry|Pad|Global|Ctx|State|Obj|Rec|Tbl|Node|Elem|Item|Buf|Sys|S_)[0-9A-Fa-f_]|_u\d+$|_80[01][0-9a-fA-F]{5}$"
)
UNK_FIELD_RE = re.compile(r"\b(?!f32\b|f64\b)(?:unk_?[0-9a-fA-F]+|f_?0x[0-9a-fA-F]+|field_0x[0-9a-fA-F]+|f[0-9A-Fa-f]{0,4}[0-9][0-9A-Fa-f]{0,4}|f[A-F]{1,5})\b")
M2C_LOCAL_RE = re.compile(r"\b(?!speed\d*\b)(?:temp_[a-z0-9_]+|var_[a-z0-9_]+|sp[0-9A-Fa-f]{0,3}[0-9][0-9A-Fa-f]{0,3}|sp[A-F]{2,4}|phi_[a-z0-9_]+|arg[0-9]+)\b")


def _bucket(sec):
    if sec == ".boot.text":
        return "boot"
    if sec.startswith(".ovl01."):
        return "ovl01"
    return "ovl02..38"


def compute_status():
    tu_map = json.load(open(os.path.join(DECOMP_DIR, "config", "tu_map.json")))["tus"]

    ld_d = 0
    ld_func = 0
    ld_named = 0
    for ln in open(os.path.join(DECOMP_DIR, "linker", "symbol_addrs.ld")):
        m = re.match(r"^\s*(?:PROVIDE\s*\(\s*)?([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+)\s*\)?\s*;", ln)
        if not m:
            continue
        nm = m.group(1)
        if HEX_D_RE.match(nm):
            ld_d += 1
        elif HEX_FUNC_RE.match(nm):
            ld_func += 1
        else:
            ld_named += 1

    funcs_by_seg = {b: {"named": 0, "unnamed": 0} for b in ("boot", "ovl01", "ovl02..38")}
    tot_gro = 0
    tot_unk_typedefs = 0
    tot_unk_fields = 0
    tot_m2c_locals = 0
    anon_files = []
    tu_rows = []

    for t in tu_map:
        sec = t["section"]
        bkt = _bucket(sec)
        src_rel = t.get("src", f"src/{t['id']}.c")
        obj = os.path.join(DECOMP_DIR, "build", "matching", t["id"] + ".o")
        named_f = 0
        unnamed_f = 0
        if os.path.exists(obj):
            shdrs, _, elf_syms, _ = pfi.parse_elf32_obj(obj)
            for s in elf_syms:
                if s["type"] == 2 and 0 < s["shndx"] < len(shdrs) and shdrs[s["shndx"]]["name"] == sec:
                    if HEX_FUNC_RE.match(s["name"]):
                        unnamed_f += 1
                    else:
                        named_f += 1
        funcs_by_seg[bkt]["named"] += named_f
        funcs_by_seg[bkt]["unnamed"] += unnamed_f

        txt = pathlib.Path(os.path.join(DECOMP_DIR, src_rel)).read_text(errors="replace")
        clean_txt = decomp_audit.sanitize_source(txt)
        n_gro = len(set(HEX_GRO_RE.findall(clean_txt)))
        n_d_refs = len(set(re.findall(r"\b(?:ovl[0-9]{2}_)?D_[0-9a-fA-F]{8}\b", clean_txt)))
        n_f_refs = len(set(re.findall(r"\b(?:func_[0-9a-fA-F]{8}|ovl[0-9]{2}_[0-9a-fA-F]{8})\b", clean_txt)))
        td_set = {m.group(1) for m in re.finditer(r"\}\s*([A-Za-z_][A-Za-z0-9_]*)\s*;", clean_txt)}
        n_unk_td = sum(1 for tn in td_set if UNK_TYPEDEF_RE.search(tn))
        n_unk_fld = len(UNK_FIELD_RE.findall(clean_txt))
        n_m2c_loc = len(M2C_LOCAL_RE.findall(clean_txt))
        is_anon = bool(ANON_FILE_RE.search(t["id"]))
        if is_anon:
            anon_files.append(t["id"])

        tot_gro += n_gro
        tot_unk_typedefs += n_unk_td
        tot_unk_fields += n_unk_fld
        tot_m2c_locals += n_m2c_loc

        if unnamed_f == 0 and n_unk_td == 0 and n_unk_fld == 0 and n_gro == 0 and not is_anon:
            state = "complete"
        elif unnamed_f == 0 and not is_anon:
            state = "funcs_done"
        else:
            state = "pending"
        tu_rows.append({
            "id": t["id"],
            "section": sec,
            "vma": t["text_vma"],
            "size": t["text_size"],
            "funcs_named": named_f,
            "funcs_unnamed": unnamed_f,
            "d_refs": n_d_refs,
            "func_refs": n_f_refs,
            "g_ro": n_gro,
            "unk_typedefs": n_unk_td,
            "unk_fields": n_unk_fld,
            "m2c_locals": n_m2c_loc,
            "anon_filename": is_anon,
            "status": state,
        })

    tot_fn_named = sum(v["named"] for v in funcs_by_seg.values())
    tot_fn_unnamed = sum(v["unnamed"] for v in funcs_by_seg.values())

    source_audits = {}
    for source_root in ("src", "include"):
        source_audits[source_root] = decomp_audit.audit_tree(
            os.path.join(DECOMP_DIR, source_root), details=True
        )
    audit_switches = {"cases_total": 0, "cases_raw_int": 0, "cases_named": 0, "cases_char": 0, "cases_expression": 0}
    audit_patterns = {k: 0 for k in decomp_audit.PATTERNS}
    audit_naming = {"generic_typedef_aliases": 0, "address_based_identifiers": 0, "address_based_identifier_files": 0}
    address_names = set()
    raw_case_files = set()
    for audit in source_audits.values():
        for key in audit_switches:
            audit_switches[key] += audit["switches"][key]
        for key in audit_patterns:
            audit_patterns[key] += audit["patterns"][key]
        for key in audit_naming:
            audit_naming[key] += audit["naming"][key]
        for row in audit["details"]["address_identifiers"]:
            address_names.add(row["name"])
        raw_case_files.update(row["file"] for row in audit["details"]["cases"] if row["category"] == "raw_int")
    audit_naming["address_based_identifier_names"] = len(address_names)
    audit_naming["raw_int_switch_case_files"] = len(raw_case_files)

    return {
        "summary": {
            "tus_total": len(tu_map),
            "functions_named": tot_fn_named,
            "functions_unnamed": tot_fn_unnamed,
            "functions_total": tot_fn_named + tot_fn_unnamed,
            "functions_by_segment": funcs_by_seg,
            "symbol_addrs_named": ld_named,
            "symbol_addrs_D_unnamed": ld_d,
            "symbol_addrs_func_unnamed": ld_func,
            "inline_g_ro_unnamed": tot_gro,
            "unk_typedefs_total": tot_unk_typedefs,
            "unk_field_tokens_total": tot_unk_fields,
            "m2c_local_tokens_total": tot_m2c_locals,
            "anon_tu_filenames": len(anon_files),
            "tus_complete": sum(1 for x in tu_rows if x["status"] == "complete"),
            "tus_funcs_done": sum(1 for x in tu_rows if x["status"] == "funcs_done"),
            "tus_pending": sum(1 for x in tu_rows if x["status"] == "pending"),
            "source_files_scanned": sum(x["files_scanned"] for x in source_audits.values()),
            "source_undefined_type_tokens": audit_patterns["undefined_types"],
            "source_untyped_ptr_index": audit_patterns["untyped_ptr_index"],
            "source_tbaa_field_cast": audit_patterns["tbaa_field_cast"],
            "source_pad_field_access": audit_patterns["pad_field_access"],
            "source_midfile_externs": audit_patterns["midfile_externs"],
            "source_goto_block_n": audit_patterns["goto_block_n"],
            "source_generic_typedef_aliases": audit_naming["generic_typedef_aliases"],
            "source_address_based_identifiers": audit_naming["address_based_identifiers"],
            "source_address_based_identifier_names": audit_naming["address_based_identifier_names"],
            "source_address_based_identifier_files": audit_naming["address_based_identifier_files"],
            "source_raw_int_switch_cases": audit_switches["cases_raw_int"],
            "source_named_switch_cases": audit_switches["cases_named"],
            "source_char_switch_cases": audit_switches["cases_char"],
            "source_expression_switch_cases": audit_switches["cases_expression"],
            "source_raw_int_switch_case_files": audit_naming["raw_int_switch_case_files"],
            "source_switch_cases_total": audit_switches["cases_total"],
        },
        "anon_filenames": anon_files,
        "tus": tu_rows,
        "source_audits": {
            root: {k: v for k, v in audit.items() if k != "details"}
            for root, audit in source_audits.items()
        },
    }


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--write", action="store_true", help="Write config/naming_progress.json")
    ap.add_argument("--subsys", help="Filter per-TU summary by prefix (e.g., ovl01/game/)")
    args = ap.parse_args()

    st = compute_status()
    s = st["summary"]
    pct_fn = 100.0 * s["functions_named"] / max(1, s["functions_total"])
    print(f"=== RE2 N64 Naming & Cleanup Status ({s['tus_total']} TUs) ===")
    print(f"Functions     : {s['functions_named']:4d} / {s['functions_total']:4d} named ({pct_fn:5.2f}%), {s['functions_unnamed']} unnamed")
    for seg, d in s["functions_by_segment"].items():
        print(f"  {seg:14s}: {d['named']:4d} named, {d['unnamed']:4d} unnamed")
    print(f"symbol_addrs  : {s['symbol_addrs_named']:4d} named, {s['symbol_addrs_D_unnamed']:4d} D_*, {s['symbol_addrs_func_unnamed']:4d} func_*")
    print(f"Inline g_ro_* : {s['inline_g_ro_unnamed']:4d}")
    print(f"Unk typedefs  : {s['unk_typedefs_total']:4d} | unk*/f_0x*/fNN field tokens: {s['unk_field_tokens_total']} | m2c locals/args: {s['m2c_local_tokens_total']}")
    print(f"Anon TU files : {s['anon_tu_filenames']:4d} / {s['tus_total']} TUs")
    print(f"TU status     : {s['tus_complete']} complete, {s['tus_funcs_done']} funcs_done, {s['tus_pending']} pending")
    print(
        f"Source audit  : {s['source_files_scanned']} C/H files | ptr-offset casts: {s['source_untyped_ptr_index']} | "
        f"tbaa casts: {s['source_tbaa_field_cast']} | pad access: {s['source_pad_field_access']} | "
        f"goto block_N: {s['source_goto_block_n']} | midfile externs: {s['source_midfile_externs']} | "
        f"raw switch cases: {s['source_raw_int_switch_cases']}/{s['source_switch_cases_total']} | "
        f"generic typedefs: {s['source_generic_typedef_aliases']} | "
        f"addr names: {s['source_address_based_identifier_names']} ({s['source_address_based_identifiers']} occ)"
    )
    if args.subsys:
        for row in st["tus"]:
            if row["id"].startswith(args.subsys):
                print(
                    f"  {row['status']:10s} {row['id']:36s} named={row['funcs_named']} un={row['funcs_unnamed']} "
                    f"unk_td={row['unk_typedefs']} unk_f={row['unk_fields']}"
                )
    if args.write:
        out_p = os.path.join(DECOMP_DIR, "config", "naming_progress.json")
        json.dump(st, open(out_p, "w"), indent=2)
        print(f"Wrote {out_p}")


if __name__ == "__main__":
    main()
