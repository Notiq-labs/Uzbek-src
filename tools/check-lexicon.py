#!/usr/bin/env python3
"""check-lexicon.py: every word of src/lexicon/lexicon.txt gets exactly one reading from the compiled rules.
Two entries that disagree (the same word written twice, in two scripts or twice in one) show here as a word with several readings."""
import collections, os, re, subprocess, sys
here = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
code = open(os.path.join(here, "tools", "gen-lexicon.py"), encoding="utf-8").read().split("whole, begin, bad = {}, {}, []")[0]
ns = {"__file__": os.path.join(here, "tools", "gen-lexicon.py")}; exec(code, ns)
words = []
for l in open(os.path.join(here, "src", "lexicon", "lexicon.txt"), encoding="utf-8"):
    l = l.strip()
    if l and not l.startswith(";"): words.append(ns["parse"](l)[1])
script = "source g2p.foma\nregex toSounds .o. Lexicon;\n" + "".join("apply down %s\n" % w for w in words) + "quit\n"
out = subprocess.run(["foma", "-q"], input=script, capture_output=True, text=True, cwd=os.path.join(here, "src", "scripts", "Uzbek")).stdout
res, cur = collections.OrderedDict(), None
for line in out.split("\n"):
    if line.startswith("apply down "): cur = line[11:]; res[cur] = set()
    elif cur is not None and (line.startswith("/") or line == "???"): res[cur].add(line)
bad = {k: v for k, v in res.items() if len(v) != 1 or "???" in v}
for k, v in bad.items(): print("%s: %s" % (k, " | ".join(sorted(v))))
print("lexicon: %d words, %d without exactly one reading" % (len(res), len(bad)))
sys.exit(1 if bad else 0)
