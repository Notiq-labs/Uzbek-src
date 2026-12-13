# Manifest

Snapshot date: 2026-12-14

- `src/scripts/Uzbek`: the foma sources of the pack, `phonemes.xml`, `labelling.xml`
- `../Uzbek-bin`: the compiled runtime data (its own repository), with the folder `notiq/` (the description of the language
  for Notiq TTS: the stress tables, the two stress steps in C++, the phone table, the sample sentences) and the dictionary
  `userdict/src/dict.txt`
- `CHANGES.md`: what was changed against RHVoice/Uzbek-src and RHVoice/Uzbek-bin, and from which of their commits
- `src/lexicon/lexicon.txt`: the words the rules cannot guess, one entry for every script (`CHANGES.md`);
  `src/scripts/Uzbek/lexicon.foma` is made from it and is kept in the repository so that the rules build without the tool
- `tools`: `build.sh`, `gen-lexicon.py`, `check-lexicon.py`, `engine-test.sh`, `att2bin.py`
- `tests`: `engine.cases` (end-to-end, each group names its rule)

Not tracked: `build/`.

Six transducers have sources that are built here: `g2p`, `gpos`, `lseq`, `numbers`, `spell`, `tok`. The other files of
the compiled pack (`downcase`, `emoji`, `key`, `msg`, `pg2p`, `syl`, `phrasing.dt`, `graph.txt`) are the ones of
RHVoice/Uzbek-bin, unchanged.
