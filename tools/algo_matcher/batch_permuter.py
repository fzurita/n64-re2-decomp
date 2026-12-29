#!/usr/bin/env python3
"""batch_permuter.py — Automated Zero-Peeking Batch `decomp-permuter` Runner + Tier B Polish.

Automates the entire `decomp-permuter` lifecycle for either a single C file or an entire
near-miss queue (e.g. `near_misses_queue.json` produced by `first_pass_hillclimb.py`, or any
`hard_h*_pack*.json` WIP pack):

  1. Auto-detects compiler profile (`binary_oracle.fingerprint_profiles`) and preserves
     leading `@rodata_f32` / `@rodata_f64` directives across `cpp -P` and inside `compile.sh`.
  2. Auto-assembles `target.o` from `m2c_asm/<fn>.s` OR synthesizes `target.s` directly
     from raw retail ROM bytes (`.word 0x...`) so it works even without an existing `.s` file.
  3. Runs a 2-phase permuter schedule:
       - Phase 1 (35% budget, files > 60 lines): STABS-hotspot `#pragma _permuter randomizer start/end`
       - Phase 2 (65% budget): full-function multi-core `permuter.py --stop-on-zero`
         (with `--stack-diffs` enabled automatically when `size_diff == 0`)
  4. Strips permuter pragmas, scrubs `new_var* -> _pv*`, verifies every top `output-*` candidate
     against retail `.text` + `.rodata` (`binary_oracle.eval_candidate_zero_peek`) AND strict
     Pure-C hygiene (`asm_hygiene_check.py --strict`, `FAIL=0`).
  5. If a permuter candidate improves `dw` without reaching `0`, runs an automatic white-box
     Tier B polish pass (`perm+B`) to finish it to `dw=0`!
  6. Optionally exports ready-to-resume permuter workspaces (`--keep-workspaces <dir>`) for
     unmatched near-misses so you can manually tweak `PERM_RANDOMIZE`/`PERM_GENERAL`.

Examples:
  # 1) Feed directly from first_pass_hillclimb.py output!
  python3 tools/algo_matcher/batch_permuter.py \\
    --manifest /tmp/ovl22_pass1/near_misses_queue.json \\
    --max-dw 12 --timeout 25 --jobs 4 --out-dir /tmp/ovl22_perm

  # 2) Single function with persistent workspace for manual follow-up
  python3 tools/algo_matcher/batch_permuter.py \\
    --input /path/to/fn.c --vma 0x80036a30 --size 252 --sec .ovl01.text1 --name func_80036a30 \\
    --timeout 30 --jobs 4 --out-dir /tmp/perm_out --keep-workspaces /tmp/perm_ws
"""
import argparse
import glob
import json
import os
import re
import shutil
import stat
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)

import binary_oracle as bo
import solver
import tier_a_frontend as ta
import tier_b_whitebox as tb
import tier_c_hotspot_search as tc


def _assemble_target_o(vma: int, size: int, sec: str, fn_name: str, target_s: str, target_o: str, env: dict) -> bool:
    """Assemble `target.o` from `m2c_asm/<fn>.s`, falling back to raw retail `.word` stream!"""
    group = bo.group_from_section(sec)
    s_path = bo.DECOMP_DIR / "build" / f"m2c_{group}" / "m2c_asm" / f"{fn_name}.s"
    if s_path.exists():
        body_s = s_path.read_text(errors="ignore")
    else:
        # Pure retail fallback: works on ANY function even without an m2c_asm/*.s file!
        words = bo.get_retail_words(vma, size, sec)
        w_lines = [f"    .word 0x{w:08x}" for w in words]
        body_s = f"glabel {fn_name}\n" + "\n".join(w_lines) + "\n"

    with open(target_s, "w") as f:
        f.write(
            ".macro glabel label\n    .global \\label\n    \\label:\n.endm\n"
            f'.set noat\n.set noreorder\n.section {sec}, "ax", @progbits\n'
            + body_s
        )
    r_as = subprocess.run(
        [tb.MIPS_AS, "-EB", "-march=vr4300", "-mtune=vr4300", "-mabi=32", "-G", "0", "-o", target_o, target_s],
        env=env, capture_output=True, text=True,
    )
    return r_as.returncode == 0 and os.path.exists(target_o)


def permute_one(
    item: dict,
    timeout_s: int = 25,
    jobs: int = 4,
    tier_b_polish: bool = True,
    keep_workspace_dir: str = None,
) -> dict:
    """Run automated 2-phase STABS-scoped + full-function `decomp-permuter` + Tier B polish on one function."""
    t0 = time.time()
    fn_name = item["name"]
    vma = int(item["vma"], 0) if isinstance(item["vma"], str) else int(item["vma"])
    size = int(item["size"])
    sec = item["section"]
    src = item["code"]
    ro_vma = int(item["rodata_vma"], 0) if item.get("rodata_vma") else None
    ro_sz = int(item["rodata_size"]) if item.get("rodata_size") else None

    if not (os.path.exists(tc.M2C_PYTHON) and os.path.exists(tc.PERM_PY)):
        return {"name": fn_name, "matched": False, "error": "decomp-permuter or m2c venv missing"}

    words = bo.get_retail_words(vma, size, sec)
    profile = item.get("profile") or bo.fingerprint_profiles(words, sec)["profiles"][0]

    own_td = None
    if keep_workspace_dir:
        pdir = os.path.join(keep_workspace_dir, fn_name)
        os.makedirs(pdir, exist_ok=True)
    else:
        own_td = tempfile.TemporaryDirectory(prefix=f"bperm_{fn_name}_")
        pdir = own_td.name

    # Baseline eval + STABS hotspot localization
    init_c = os.path.join(pdir, "raw.c")
    init_o = os.path.join(pdir, "raw.o")
    open(init_c, "w").write(src)
    init_ev = bo.eval_candidate_zero_peek(
        vma, size, init_c, init_o, profile, sec,
        rodata_vma=ro_vma, rodata_size=ro_sz, compute_aligned=False, check_hygiene=False,
    )
    init_dw = init_ev.get("dw", 9999) if init_ev.get("ok") else 9999
    init_szd = init_ev.get("size_diff", 9999) if init_ev.get("ok") else 9999

    if ta._is_win(init_ev) and solver.verify_hygiene_code(src, pdir):
        if own_td is not None: own_td.cleanup()
        return {
            "name": fn_name, "vma": f"0x{vma:08x}", "size": size, "section": sec, "profile": profile,
            "matched": True, "solved_by": "already_0", "hygiene_ok": True,
            "init_dw": 0, "final_dw": 0, "final_szd": 0, "elapsed_s": round(time.time() - t0, 2), "code": src,
        }

    # Extract fresh STABS hotspot lines if not supplied
    hotspots = item.get("hotspot_lines") or []
    if not hotspots and init_ev.get("ok"):
        diag = tb._run_whitebox_diag(src, profile, pdir)
        hotspots = tb.extract_hotspot_lines(src, init_ev, diag, pad=4, include_inlines=True)

    # Preprocess via cpp -P preserving @rodata_* directives
    ro_hdr = "\n".join(ln for ln in src.splitlines()[:6] if "@rodata_" in ln)
    r_cpp = subprocess.run(
        ["cpp", "-P", "-nostdinc", "-I", str(bo.DECOMP_DIR / "include"), "-I", str(bo.DECOMP_DIR), init_c],
        capture_output=True, text=True,
    )
    if r_cpp.returncode != 0 or not r_cpp.stdout.strip():
        if own_td is not None: own_td.cleanup()
        return {
            "name": fn_name, "vma": f"0x{vma:08x}", "size": size, "section": sec, "profile": profile,
            "matched": False, "solved_by": None, "hygiene_ok": None,
            "init_dw": init_dw, "final_dw": init_dw, "final_szd": init_szd,
            "elapsed_s": round(time.time() - t0, 2), "error": "cpp failed", "code": src,
        }

    full_cpp = r_cpp.stdout
    scoped_cpp = tc._inject_permuter_hotspot_pragmas(full_cpp, src, hotspots) if len(full_cpp.splitlines()) > 60 else None

    env = dict(os.environ)
    env["PATH"] = f"{tb.BINUTILS_BIN}:{env.get('PATH', '')}"
    env["LD_LIBRARY_PATH"] = f"{tb.BINUTILS_LIB}:{env.get('LD_LIBRARY_PATH', '')}"

    target_s = os.path.join(pdir, "target.s")
    target_o = os.path.join(pdir, "target.o")
    if not _assemble_target_o(vma, size, sec, fn_name, target_s, target_o, env):
        if own_td is not None: own_td.cleanup()
        return {
            "name": fn_name, "vma": f"0x{vma:08x}", "size": size, "section": sec, "profile": profile,
            "matched": False, "solved_by": None, "hygiene_ok": None,
            "init_dw": init_dw, "final_dw": init_dw, "final_szd": init_szd,
            "elapsed_s": round(time.time() - t0, 2), "error": "target.o assemble failed", "code": src,
        }

    # Build compile.sh wrapper & settings.toml
    csh = os.path.join(pdir, "compile.sh")
    wrap_py = str(bo.DECOMP_TOOLS / "sn64_cc_wrap.py")
    with open(csh, "w") as f:
        f.write("#!/usr/bin/env bash\nset -euo pipefail\n")
        if ro_hdr:
            f.write('TMPF=$(mktemp --suffix=.c)\ntrap \'rm -f "$TMPF"\' EXIT\n')
            f.write(f'printf "%s\\n" {ro_hdr!r} > "$TMPF"\ncat "$1" >> "$TMPF"\n')
            f.write(f'exec "{sys.executable}" "{wrap_py}" --profile={profile} -I "{bo.DECOMP_DIR}/include" -I "{bo.DECOMP_DIR}" --section={sec} "$TMPF" -o "$3"\n')
        else:
            f.write(f'exec "{sys.executable}" "{wrap_py}" --profile={profile} -I "{bo.DECOMP_DIR}/include" -I "{bo.DECOMP_DIR}" --section={sec} "$1" -o "$3"\n')
    os.chmod(csh, os.stat(csh).st_mode | stat.S_IXUSR)
    with open(os.path.join(pdir, "settings.toml"), "w") as f:
        f.write(f'func_name = "{fn_name}"\ncompiler_type = "gcc"\n')

    base_c_p = os.path.join(pdir, "base.c")

    def _dw_key(ev):
        if not ev or not ev.get("ok"):
            return (10**9, 10**9, 10**9)
        rp = 0 if ev.get("rodata_ok", True) else 100
        return (ev["size_diff"] + rp * 4, ev["dw"], ev["op_dw"])

    best_c, best_ev = src, init_ev
    matched = False
    solved_by = None

    def _run_phase(cpp_text: str, budget_s: int, phase_tag: str, extra_flags: list = None):
        nonlocal best_c, best_ev, matched, solved_by
        with open(base_c_p, "w") as f:
            if ro_hdr:
                f.write(ro_hdr + "\n")
            f.write(cpp_text)
        for ent in os.listdir(pdir):
            if ent.startswith("output-"):
                shutil.rmtree(os.path.join(pdir, ent), ignore_errors=True)
        cmd = [
            "timeout", str(max(3, budget_s)), tc.M2C_PYTHON, tc.PERM_PY,
            "-j", str(max(1, jobs)), "--stop-on-zero", "--quiet",
            *(extra_flags or []),
            pdir,
        ]
        try:
            subprocess.run(cmd, env=env, capture_output=True, text=True)
        except Exception:
            return
        outs = [ent for ent in os.listdir(pdir) if ent.startswith("output-")]
        def _okey(ent):
            try: return (int(ent.split("-")[1]), ent)
            except Exception: return (10**9, ent)
        outs.sort(key=_okey)
        for ent in outs[:5]:
            cp_out = os.path.join(pdir, ent, "source.c")
            if not os.path.exists(cp_out):
                continue
            txt = open(cp_out, errors="ignore").read()
            txt = "\n".join(ln for ln in txt.splitlines() if not ln.strip().startswith("#pragma _permuter")) + "\n"
            if ro_hdr and "@rodata_" not in txt:
                txt = ro_hdr + "\n" + txt
            txt = re.sub(r"\bnew_var(\d*)\b", r"_pv\1", txt)
            chk_c = os.path.join(pdir, f"chk_{phase_tag}_{ent}.c")
            chk_o = os.path.join(pdir, f"chk_{phase_tag}_{ent}.o")
            open(chk_c, "w").write(txt)
            ev = bo.eval_candidate_zero_peek(
                vma, size, chk_c, chk_o, profile, sec,
                rodata_vma=ro_vma, rodata_size=ro_sz, compute_aligned=False, check_hygiene=False,
            )
            if ta._is_win(ev) and tc._check_hygiene(chk_c):
                best_c, best_ev = txt, ev
                matched = True
                solved_by = f"perm_{phase_tag}"
                return
            if _dw_key(ev) < _dw_key(best_ev):
                best_c, best_ev = txt, ev

    # Phase 1: STABS-hotspot-scoped permuter (35% budget) on larger functions
    if scoped_cpp is not None:
        b1 = max(4, int(timeout_s * 0.35))
        _run_phase(scoped_cpp, b1, "scoped")

    # Phase 2: Full-function permuter (remaining budget, minimum 6s)
    if not matched:
        rem = max(6, timeout_s - int(time.time() - t0))
        extra = ["--stack-diffs"] if init_szd == 0 else []
        _run_phase(full_cpp, rem, "full", extra_flags=extra)

    # Restore clean base.c in kept workspace if unmatched (pointing at best_c!)
    if keep_workspace_dir and not matched:
        with open(base_c_p, "w") as f:
            if ro_hdr:
                f.write(ro_hdr + "\n")
            f.write(scoped_cpp or full_cpp)

    # Phase 3: Automatic white-box Tier B polish if permuter lowered dw!
    if not matched and tier_b_polish and best_ev.get("ok") and _dw_key(best_ev) < _dw_key(init_ev):
        rb = tb.run_tier_b(
            best_c, vma, size, sec, profile,
            rodata_vma=ro_vma, rodata_size=ro_sz,
            max_rounds=2, jobs=jobs, time_limit_s=5.0, tmp_dir=pdir,
        )
        if _dw_key(rb["eval"]) < _dw_key(best_ev):
            best_c, best_ev = rb["code"], rb["eval"]
        if rb["matched"] and solver.verify_hygiene_code(best_c, pdir):
            matched = True
            solved_by = "perm+Tier_B"

    hyg_ok = solver.verify_hygiene_code(best_c, pdir) if matched else None
    uses_l30 = ("<< 1) & 1U" in best_c) or ("_p0 =" in best_c)
    if own_td is not None:
        own_td.cleanup()

    return {
        "name": fn_name,
        "vma": f"0x{vma:08x}",
        "size": size,
        "section": sec,
        "profile": profile,
        "matched": bool(matched and hyg_ok),
        "solved_by": solved_by,
        "hygiene_ok": hyg_ok,
        "uses_l30": uses_l30,
        "init_dw": init_dw,
        "final_dw": best_ev.get("dw", 9999) if best_ev.get("ok") else 9999,
        "final_szd": best_ev.get("size_diff", 9999) if best_ev.get("ok") else 9999,
        "improved": _dw_key(best_ev) < _dw_key(init_ev),
        "elapsed_s": round(time.time() - t0, 2),
        "code": best_c,
    }


def _load_perm_queue(args) -> list:
    items = []
    if args.input:
        items.append({
            "name": args.name, "vma": args.vma, "size": args.size, "section": args.sec,
            "profile": args.profile, "code": open(args.input).read(),
        })
    elif args.manifest:
        raw = json.load(open(args.manifest))
        rows = raw.get("items", raw.get("near_misses", raw)) if isinstance(raw, dict) else raw
        for r in rows:
            dw_v = r.get("dw", r.get("final_dw", r.get("best_dw", 0)))
            szd_v = r.get("size_diff", r.get("final_szd", 0))
            if args.max_dw is not None and dw_v > args.max_dw:
                continue
            if args.max_szd is not None and szd_v > args.max_szd:
                continue
            code = r.get("code")
            if not code:
                cp = r.get("c_path") or r.get("out_path") or r.get("wip")
                if cp and not os.path.exists(cp):
                    cp = os.path.join(str(bo.DECOMP_DIR), cp)
                if cp and os.path.exists(cp):
                    code = open(cp).read()
            if not code:
                continue
            items.append({
                "name": r["name"], "vma": r["vma"], "size": int(r["size"]),
                "section": r["section"], "profile": r.get("profile"),
                "hotspot_lines": r.get("hotspot_lines") or [],
                "code": code,
            })
    elif args.wip_pack:
        for p in sorted(glob.glob(args.wip_pack)):
            rows = json.load(open(p))
            if not isinstance(rows, list):
                continue
            for r in rows:
                if not isinstance(r, dict) or not r.get("wip"):
                    continue
                if args.max_dw is not None and r.get("best_dw", 999) > args.max_dw:
                    continue
                wp = r["wip"]
                if not os.path.exists(wp):
                    wp = os.path.join(str(bo.DECOMP_DIR), wp)
                if not os.path.exists(wp):
                    continue
                items.append({
                    "name": r["name"], "vma": r["vma"], "size": int(r["size"]),
                    "section": r["section"], "profile": r.get("profile"), "code": open(wp).read(),
                })
    if args.limit and args.limit > 0:
        items = items[: args.limit]
    return items


def main():
    ap = argparse.ArgumentParser(description="Automated Zero-Peeking Batch decomp-permuter Runner")
    src_g = ap.add_mutually_exclusive_group(required=True)
    src_g.add_argument("--manifest", help="Queue JSON (e.g. near_misses_queue.json from first_pass_hillclimb.py)")
    src_g.add_argument("--wip-pack", help="WIP pack JSON path or glob")
    src_g.add_argument("--input", help="Single C file (requires --vma, --size, --sec, --name)")

    ap.add_argument("--vma", default=None)
    ap.add_argument("--size", type=int, default=None)
    ap.add_argument("--sec", default=None)
    ap.add_argument("--name", default=None)
    ap.add_argument("--profile", default=None)

    ap.add_argument("--max-dw", type=int, default=12, help="Only permute entries with dw <= N")
    ap.add_argument("--max-szd", type=int, default=8, help="Only permute entries with size_diff <= N")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--timeout", type=int, default=25, help="Permuter wall-clock budget per function (s)")
    ap.add_argument("--jobs", type=int, default=4, help="decomp-permuter worker threads (-j)")
    ap.add_argument("--no-tier-b-polish", action="store_true")
    ap.add_argument("--keep-workspaces", default=None, help="Directory to retain permuter workspaces for manual follow-up")
    ap.add_argument("--out-dir", required=True, help="Output directory for matched/, improved/, permuter_summary.json")
    args = ap.parse_args()

    if args.input and not (args.vma and args.size and args.sec and args.name):
        ap.error("--input requires --vma, --size, --sec, and --name")

    queue = _load_perm_queue(args)
    if not queue:
        print("No functions matched permuter filters.", file=sys.stderr)
        sys.exit(0)

    os.makedirs(os.path.join(args.out_dir, "matched"), exist_ok=True)
    os.makedirs(os.path.join(args.out_dir, "improved"), exist_ok=True)
    if args.keep_workspaces:
        os.makedirs(args.keep_workspaces, exist_ok=True)

    t_all = time.time()
    print(f"=== Batch Permuter: N={len(queue)}, timeout={args.timeout}s/fn, jobs={args.jobs}, max_dw={args.max_dw} ===", flush=True)

    results = []
    n_matched, n_improved = 0, 0
    matched_bytes = 0

    for idx, it in enumerate(queue, 1):
        res = permute_one(
            it,
            timeout_s=args.timeout,
            jobs=args.jobs,
            tier_b_polish=not args.no_tier_b_polish,
            keep_workspace_dir=args.keep_workspaces,
        )
        code = res.pop("code", "")
        results.append(res)

        if res["matched"]:
            n_matched += 1
            matched_bytes += res["size"]
            mp = os.path.join(args.out_dir, "matched", f"{res['name']}.c")
            open(mp, "w").write(code)
            res["out_path"] = mp
            st = f"MATCH({res['solved_by']})" + (" [L30]" if res.get("uses_l30") else "")
        elif res.get("improved"):
            n_improved += 1
            ip = os.path.join(args.out_dir, "improved", f"{res['name']}.c")
            open(ip, "w").write(code)
            res["out_path"] = ip
            st = f"IMPROVED dw={res['final_dw']}"
        else:
            st = f"dw={res['final_dw']}"

        print(
            f"[{idx:3d}/{len(queue):3d}] {res['name']:18s} ({res['size']:4d}B) | "
            f"dw {res['init_dw']:3d} -> {st:22s} | {res['elapsed_s']:5.2f}s",
            flush=True,
        )

    summary = {
        "total": len(queue),
        "matched": n_matched,
        "improved": n_improved,
        "matched_bytes": matched_bytes,
        "elapsed_s": round(time.time() - t_all, 2),
        "results": results,
    }
    sp = os.path.join(args.out_dir, "permuter_summary.json")
    with open(sp, "w") as f:
        json.dump(summary, f, indent=2)
    print(f"\n=== Batch Permuter Complete: {n_matched}/{len(queue)} matched ({matched_bytes:,} B), {n_improved} improved ({summary['elapsed_s']}s) -> {sp} ===")


if __name__ == "__main__":
    main()
