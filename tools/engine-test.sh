#!/usr/bin/env bash
# End-to-end test through the real RHVoice front end.
# tests/engine.cases: "text<TAB>expected", where expected is the output of RHVoice-transcribe-sentences -s without "pau".
# Reads the compiled pack from a checkout of Uzbek-bin next to this repository (or from $UZBEK_BIN); the RHVoice
# installation ($RHVOICE_ROOT, by default ~/tts/RHVoice) is not changed: the pack is given through a temporary data folder.
# "tools/engine-test.sh --write" prints the cases with the current output as expected (to make the table after a wanted change).
set -uo pipefail
here="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
rhv="${RHVOICE_ROOT:-$HOME/tts/RHVoice}"
bin="$(cd -- "${UZBEK_BIN:-$here/../Uzbek-bin}" && pwd)"
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
mkdir -p "$tmp/data/languages"; ln -s "$bin" "$tmp/data/languages/Uzbek"; ln -s "$rhv/data/voices" "$tmp/data/voices"
mapfile -t rows < <(grep -v '^#' "$here/tests/engine.cases" | grep -v '^\s*$')
{ echo '<speak xml:lang="uz">'; for r in "${rows[@]}"; do printf '<s>%s</s>\n' "${r%%$'\t'*}"; done; echo '</speak>'; } > "$tmp/in.ssml"
RHVOICE_DATA_PATH="$tmp/data" LD_LIBRARY_PATH="$rhv/local/lib" "$rhv/local/bin/RHVoice-transcribe-sentences" -s "$tmp/in.ssml" "$tmp/out.txt" || exit 1
mapfile -t outs < <(sed -E 's/(^| )pau( |$)/ /g; s/(^| )pau( |$)/ /g; s/^ +| +$//g; s/ +/ /g' "$tmp/out.txt")
[ "${#outs[@]}" = "${#rows[@]}" ] || { echo "engine: ${#rows[@]} cases, ${#outs[@]} lines of output"; exit 1; }
if [ "${1:-}" = "--write" ]; then
  i=0; while IFS= read -r line; do
    case "$line" in ''|'#'*) printf '%s\n' "$line";; *) printf '%s\t%s\n' "${line%%$'\t'*}" "${outs[$i]}"; i=$((i+1));; esac
  done < "$here/tests/engine.cases"; exit 0
fi
pass=0; fail=0
for i in "${!rows[@]}"; do
  exp="${rows[$i]#*$'\t'}"; got="${outs[$i]:-}"
  if [ "$got" = "$exp" ]; then pass=$((pass+1)); else fail=$((fail+1)); printf 'FAIL %s\n  got  %s\n  want %s\n' "${rows[$i]%%$'\t'*}" "$got" "$exp"; fi
done
echo "engine: pass=$pass fail=$fail"; [ $fail -eq 0 ]
