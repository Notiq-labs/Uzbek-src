#!/usr/bin/env bash
# Build the transducers of the Uzbek pack from the foma sources.
#   foma script -> AT&T text (write att) -> RHVoice binary fst (tools/att2bin.py)
# Writes into a checkout of Uzbek-bin next to this repository (or into $UZBEK_BIN).
# Six transducers have sources that we edit: g2p gpos lseq numbers spell tok. The other files of the pack
# (downcase, emoji, key, msg, pg2p, syl, phrasing.dt, graph.txt) are the ones of RHVoice/Uzbek-bin and are kept as they are.
# Needs foma and Python 3.
set -euo pipefail
here="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
src="$here/src/scripts/Uzbek"
out="${UZBEK_BIN:-$here/../Uzbek-bin}"
bld="$here/build"
mkdir -p "$out" "$bld"
python3 "$here/tools/gen-lexicon.py" >/dev/null   # lexicon.foma
fsts=(g2p gpos lseq numbers spell tok)
[ $# -gt 0 ] && fsts=("$@")
for n in "${fsts[@]}"; do
  log="$bld/$n.log"
  ( cd "$src" && foma -q -e "source $n.foma" -e "write att $bld/$n.att" -s ) >"$log" 2>&1
  if grep -Eq '(^\*\*\*|Error|error|Not enough networks|Unknown command|undefined)' "$log" || [ ! -s "$bld/$n.att" ]; then
    echo "FAIL $n (see $log)"; grep -E '\*\*\*|rror|Unknown|undefined' "$log" | head -5; exit 1
  fi
  python3 "$here/tools/att2bin.py" "$bld/$n.att" "$out/$n.fst" >/dev/null
  echo "ok   $n.fst  $(stat -c%s "$out/$n.fst") bytes"
done
if [ $# -eq 0 ]; then
  cp "$src/phonemes.xml" "$src/labelling.xml" "$out/"
  echo "ok   phonemes.xml labelling.xml"
fi
