#!/usr/bin/env bash
# sched1_trace.sh <file.c> [extra cc1 flags...]
# Prints GCC 2.8.1's sched1 (-dS) ready-list trace for every block, followed by
# the post-sched1 insn order that local-alloc sees (from the .lreg dump).
set -euo pipefail
H=$(cd "$(dirname "$0")/../.." && pwd)
SRC=$(readlink -f "$1")
shift || true
TC="${RE2_TOOLCHAIN_DIR:-${IJIM_TOOLCHAIN_DIR:-$H/../.toolchain}}"
CC1="$TC/gcc2.8.1pm/cc1"
D=$(mktemp -d)
trap 'rm -rf "$D"' EXIT
cpp -P -nostdinc -I "$H/include" "$SRC" > "$D/in.i"
( cd "$D" && "$CC1" -quiet -G 0 -O2 -mips2 -msplit-addresses "$@" -dS -dl in.i -o out.s )
grep -E "^;; (ready|launch|insn |block|  *--|.*basic block)|hazard" "$D/in.i.sched" | grep -v "life" || true
echo "--- lreg order:"
python3 - "$D/in.i.lreg" <<'PY'
import re, sys
t = open(sys.argv[1]).read()
for m in re.finditer(r'\n\((insn|call_insn|jump_insn) (\d+) .*?\n(.*?)(?=\n\((?:insn|call_insn|jump_insn|note|code_label|barrier)|\Z)', t, re.S):
    print(m.group(2), ' '.join(m.group(3).split())[:110])
PY
