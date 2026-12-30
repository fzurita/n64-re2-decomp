#!/usr/bin/env python3
"""Audit Wave 4 LP64/LLP64 PC-port ABI readiness across all 313 RE2 TUs."""
import argparse, json, pathlib, re, sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent / "matching_kit"))
import decomp_audit

UPSTREAM_PREFIXES = ("boot/libultra/", "boot/zlib/", "boot/libgcc/", "libjpeg/", "audio/musyx/")

def classify_type(t):
    s = re.sub(r"\b(?:const|volatile|register|unsigned|signed|struct|union|enum|extern|static|inline|__inline__)\b", "", t)
    s = re.sub(r"\s+", " ", s).strip()
    if not s or s == "void":
        return "void"
    if "*" in s or "[" in s or "Fn" in s:
        return "ptr"
    if s in ("f32", "float"):
        return "f32"
    if s in ("f64", "double"):
        return "f64"
    if s in ("s64", "u64", "long long"):
        return "i64"
    return "int"

def split_params(pstr):
    p = pstr.strip()
    if p == "":
        return None  # K&R unprototyped ()
    if p == "void":
        return []
    parts, depth, cur = [], 0, []
    for ch in p:
        if ch == "(": depth += 1
        elif ch == ")": depth -= 1
        elif ch == "," and depth == 0:
            parts.append("".join(cur).strip()); cur = []; continue
        cur.append(ch)
    if cur:
        parts.append("".join(cur).strip())
    out = []
    for part in parts:
        if part == "...":
            out.append("varargs")
            continue
        if re.search(r"\(\s*\*\s*[A-Za-z_]*\s*\)", part):
            out.append("ptr")
            continue
        # Remove trailing param name if present
        if "*" in part:
            out.append("ptr")
        elif "[" in part:
            out.append("ptr")
        else:
            toks = part.split()
            # if last token looks like a param name (not a type keyword)
            if len(toks) >= 2 and toks[-1] not in ("int", "short", "long", "char", "float", "double", "void", "signed", "unsigned"):
                ty = " ".join(toks[:-1])
            else:
                ty = part
            out.append(classify_type(ty))
    return out

def parse_file_sigs(path, rel):
    txt = decomp_audit.sanitize_source(path.read_text(errors="replace"))
    lines = txt.splitlines()
    defs = {}
    externs = []
    bd = 0
    for i, ln in enumerate(lines, 1):
        s = ln.strip()
        if bd == 0 and s and not s.startswith("#"):
            # extern func decl
            m_ext = re.match(r"^extern\s+(.+?)\b([A-Za-z_][A-Za-z0-9_]*)\s*\(([^;{}]*)\)\s*;\s*$", s)
            if m_ext and not re.search(r"\(\s*\*", s):
                ret = classify_type(m_ext.group(1))
                name = m_ext.group(2)
                params = split_params(m_ext.group(3))
                externs.append((name, ret, params, rel, i, s))
            elif not s.startswith(("extern ", "typedef ", "struct ", "union ", "enum ", "static ")):
                # non-static function definition
                m_def = re.match(r"^([A-Za-z_][A-Za-z0-9_\s\*]*?)\b([A-Za-z_][A-Za-z0-9_]*)\s*\(([^;{}]*)\)\s*\{\s*$", s)
                if m_def and m_def.group(2) not in ("if", "while", "for", "switch"):
                    ret = classify_type(m_def.group(1))
                    name = m_def.group(2)
                    params = split_params(m_def.group(3))
                    defs[name] = (ret, params, rel, i, s)
        bd += ln.count("{") - ln.count("}")
    return defs, externs

def audit_4b_4c(src_root):
    gptr_by_file = {}
    pp_by_file = {}
    sptr_by_file = {}
    pp_re = re.compile(r"\*\s*\(\s*[A-Za-z_][A-Za-z0-9_\s]*\*\s*\*\s*\)")
    gptr_re = re.compile(r"^extern\s+(?:const\s+|volatile\s+)*(?:struct\s+\w+\s+|union\s+\w+\s+)?[A-Za-z_][A-Za-z0-9_]*\s*\*+\s*([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[[^\]]*\])?\s*;\s*$")
    for p in sorted(src_root.rglob("*.c")):
        rel = str(p.relative_to(src_root))
        if rel.startswith(UPSTREAM_PREFIXES):
            continue
        txt = decomp_audit.sanitize_source(p.read_text(errors="replace"))
        lines = txt.splitlines()
        # 4B: *(T **)
        pp_n = len(pp_re.findall(txt))
        if pp_n:
            pp_by_file[rel] = pp_n
        # 4B: extern T *g_foo; (non-function pointer externs)
        gn = 0
        for ln in lines:
            if "(" not in ln and gptr_re.match(ln.strip()):
                gn += 1
        if gn:
            gptr_by_file[rel] = gn
        # 4C: raw struct pointer fields (not wrapped in RE2_PTR_CELL / RE2_FPTR_CELL)
        sn = 0
        bd = 0
        in_st = False
        for ln in lines:
            s = ln.strip()
            if bd == 0 and re.match(r"^(?:typedef\s+)?(?:struct|union)\b", s) and "{" in s:
                if "}" in s:
                    body = s[s.index("{") + 1:s.rindex("}")]
                    for stmt in body.split(";"):
                        st = stmt.strip()
                        if st and "*" in st and "RE2_PTR_CELL" not in st and "RE2_FPTR_CELL" not in st:
                            sn += 1
                    continue
                in_st = True
            if in_st and bd >= 1 and s.endswith(";") and "RE2_PTR_CELL" not in s and "RE2_FPTR_CELL" not in s:
                if "*" in s and not s.startswith(("typedef ", "extern ", "#")):
                    sn += 1
            bd += ln.count("{") - ln.count("}")
            if bd == 0:
                in_st = False
        if sn:
            sptr_by_file[rel] = sn
    return gptr_by_file, pp_by_file, sptr_by_file

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args()
    src_root = pathlib.Path("decomp/src")

    all_defs = {}
    all_externs = []
    for p in sorted(src_root.rglob("*.c")):
        rel = str(p.relative_to(src_root))
        d, e = parse_file_sigs(p, rel)
        all_defs.update(d)
        all_externs.extend(e)

    # Check every extern against its definition (and cross-extern mismatches)
    conflicts_4a = []
    kr_externs = []
    for name, eret, eparams, rel, line, raw in all_externs:
        if rel.startswith(UPSTREAM_PREFIXES):
            continue
        if eparams is None:
            kr_externs.append((rel, line, name, raw))
        if name in all_defs:
            dret, dparams, drel, dline, draw = all_defs[name]
            reasons = []
            # Return mismatch: void vs non-void, ptr vs int, float vs non-float
            if eret != dret:
                # ignore void-return extern if caller ignores return? No, flag all ret mismatches!
                reasons.append(f"ret:{eret}!={dret}")
            if eparams is not None and dparams is not None:
                if len(eparams) != len(dparams) and "varargs" not in dparams:
                    reasons.append(f"argc:{len(eparams)}!={len(dparams)}")
                else:
                    for idx, (ep, dp) in enumerate(zip(eparams, dparams)):
                        if ep != dp and dp != "varargs":
                            reasons.append(f"arg{idx}:{ep}!={dp}")
            if reasons:
                conflicts_4a.append({
                    "file": rel, "line": line, "func": name,
                    "reasons": reasons, "extern": raw,
                    "def_file": drel, "def_sig": draw,
                })

    gptr, pp, sptr = audit_4b_4c(src_root)
    if args.json:
        print(json.dumps({
            "4a_conflicts": len(conflicts_4a),
            "4a_kr_externs": len(kr_externs),
            "4b_gptr": sum(gptr.values()),
            "4b_gptr_files": len(gptr),
            "4b_pp": sum(pp.values()),
            "4b_pp_files": len(pp),
            "4c_sptr": sum(sptr.values()),
            "4c_sptr_files": len(sptr),
        }, indent=2))
    else:
        print(f"=== Wave 4 LP64/LLP64 ABI Audit (non-upstream TUs) ===")
        print(f"Wave 4A: {len(conflicts_4a)} cross-TU extern/def ABI conflicts across {len(set(c['file'] for c in conflicts_4a))} files | {len(kr_externs)} K&R () externs")
        print(f"Wave 4B: {sum(gptr.values())} raw global ptr externs ({len(gptr)} files) | {sum(pp.values())} *(T**) derefs ({len(pp)} files)")
        print(f"Wave 4C: {sum(sptr.values())} raw struct pointer fields ({len(sptr)} files)")
        # Show top conflicting callee functions
        by_fn = {}
        for c in conflicts_4a:
            by_fn[c["func"]] = by_fn.get(c["func"], 0) + 1
        print("\nTop 20 conflicting callee functions (Wave 4A):")
        for fn, cnt in sorted(by_fn.items(), key=lambda x: -x[1])[:20]:
            d = all_defs[fn]
            print(f"  {cnt:3d}  {fn}  [def in {d[2]}: {d[4]}]")

if __name__ == "__main__":
    main()
