#!/usr/bin/env python3
"""gen-lexicon.py: src/lexicon/lexicon.txt -> src/scripts/Uzbek/lexicon.foma

The words whose reading the rules cannot guess (the front and the back i, the fricative j, a soft t or d of a loanword) are
listed once, in any one script, in the notation of the user dictionary: taqs(i=i^)r*, sta(t=ts)(i=i~)s(t=ts)(i=i~)ka*,
qo'l(i=i^). This script writes them as two relations of letters (whole words, and beginnings of words: a trailing *).
g2p.foma turns both sides into sounds with the letter-to-sound step, so that an entry holds for every spelling that gives the
same sounds: Latin with any apostrophe sign, Cyrillic, the alphabet of 2026.
"""
import os, re, sys
here = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
src = os.path.join(here, "src", "lexicon", "lexicon.txt")
dst = os.path.join(here, "src", "scripts", "Uzbek", "lexicon.foma")
ok = re.compile(r"^[a-zа-яёўқғҳöğşç'~^]+$")

def parse(line):
    prefix = line.endswith("*")
    body = line[:-1] if prefix else line
    if "(" not in body and body.count("=") == 1:
        lhs, rhs = body.split("=")
    else:
        lhs = rhs = ""
        for lit, a, b in re.findall(r"([^()=]+)|\(([^()=]*)=([^()=]*)\)", body):
            lhs += lit or a; rhs += lit or b
        if re.sub(r"\([^()=]*=[^()=]*\)", "", body).count("(") or "=" in re.sub(r"\([^()=]*=[^()=]*\)", "", body): return None
    lhs, rhs = (re.sub("[\u02bb\u02bc\u2018\u2019`]", "'", s.lower()) for s in (lhs, rhs))
    if not lhs or not ok.match(lhs) or not ok.match(rhs) or "~" in lhs or "^" in lhs or lhs == rhs: return None
    return prefix, lhs, rhs

def q(s):
    return " ".join("%" + c if c in "'~^" else c for c in s)

# A word of the list of the fricative j (fricativeJWords.foma) keeps its fricative j when the entry rewrites it: the list is
# looked up by spelling, and the rewritten spelling is no longer in it, so the j of the right side is marked here.
jwords = re.findall(r"\{([^}]+)\}", open(os.path.join(os.path.dirname(dst), "fricativeJWords.foma"), encoding="utf-8").read())
def keep_j(lhs, rhs):
    if not any(lhs.startswith(w) for w in jwords): return rhs
    m = re.search("[jж]", rhs)
    return rhs if not m or rhs[m.end():m.end() + 1] == "~" else rhs[:m.end()] + "~" + rhs[m.end():]

whole, begin, bad = {}, {}, []
for n, raw in enumerate(open(src, encoding="utf-8"), 1):
    line = raw.strip()
    if not line or line.startswith(";"): continue
    p = parse(line)
    if p is None: bad.append((n, line)); continue
    (begin if p[0] else whole)[p[1]] = keep_j(p[1], p[2])
if bad:
    for n, l in bad: print("line %d is not understood: %s" % (n, l), file=sys.stderr)
    sys.exit(1)
with open(dst, "w", encoding="utf-8") as f:
    f.write("# Made by tools/gen-lexicon.py from src/lexicon/lexicon.txt. Do not edit.\n\n")
    for name, d in (("LexWholeLetters", whole), ("LexBeginLetters", begin)):
        f.write("define %s \n" % name + " | \n".join("[%s]:[%s]" % (q(a), q(b)) for a, b in sorted(d.items())) + " ; \n\n")
print("lexicon.foma: %d whole words, %d beginnings" % (len(whole), len(begin)))
