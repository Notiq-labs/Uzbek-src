#!/bin/bash
# The transducers made from the sources of this repository into the compiled pack data/languages/Uzbek:
#   foma (source <name>.foma, write att <name>.att) -> tools/att2bin.py -> data/languages/Uzbek/<name>.fst
# The other files of the pack (labelling.xml, phonemes.xml, the remaining .fst, the dictionary) are kept as they are.
# Needs foma and Python 3.
set -e
cd "$(dirname "$0")/.."
for name in g2p gpos lseq numbers spell tok; do
  foma -q -e "source $name.foma" -e "write att $name.att" -s >/dev/null
  python3 tools/att2bin.py "$name.att" "data/languages/Uzbek/$name.fst"
  rm -f "$name.att"
  echo "made data/languages/Uzbek/$name.fst"
done
