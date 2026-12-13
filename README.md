# Uzbek language pack: the sources

The Uzbek language pack is a work of the RHVoice project. This repository continues the history of
[RHVoice/Uzbek-src](https://github.com/RHVoice/Uzbek-src) with the changes made for Notiq TTS: the same pack, built again
from its sources with our edits. It is not a pack of our own; `CHANGES.md` lists what we changed.

The compiled pack is in [Uzbek-bin](https://github.com/Notiq-labs/Uzbek-bin), which Notiq TTS and RHVoice both read.
`tools/build.sh` writes into a checkout of Uzbek-bin next to this one.

- editable sources: `src/scripts/Uzbek` (foma, `phonemes.xml`, `labelling.xml`)
- compiled runtime data: `../Uzbek-bin`
  - Notiq TTS: Uzbek-bin is the submodule `data/languages/Uzbek` of notiq-tts
  - RHVoice: copy or symlink `../Uzbek-bin` into `RHVoice/data/languages/`
- the list of our changes: `CHANGES.md`; what is where: `MANIFEST.md`
- build and test tools: `tools`, test cases: `tests`

## Build and test

Requirements: `foma`, Python 3; for the test, an RHVoice installation (it is not changed).

```
tools/build.sh                 # the six transducers that have sources here -> ../Uzbek-bin
tools/check-lexicon.py         # every word of src/lexicon/lexicon.txt gets exactly one reading
tools/engine-test.sh           # end-to-end test through RHVoice (tests/engine.cases)
```

## License

Copyright (C) 2023 Non-Routine LLC (the pack). Copyright (C) 2026 Abdulaziz Salimov (the changes listed in `CHANGES.md`).

This code is licensed under LGPL version 2.1 or later (`LICENSE.md`).
`tools/att2bin.py` is our own writer of the binary transducer format, under the same license.

## The description for Notiq TTS

The compiled pack (Uzbek-bin) carries, in its folder `notiq/`, what the text analysis of Notiq TTS needs besides the data RHVoice reads. RHVoice does not look into that folder.

- `notiq/pipeline.json`: the description of the language (the shared pipeline of data-only packs and the stress of Uzbek words as tables: endings, words, names); `notiq/manifest.json`: the checksums of the files it was checked against.
- `notiq/steps/stress.cpp`: the two steps of the description the rule language cannot say (`stress_by_suffix`, `stress_by_length`), in C++. Notiq builds them into `notiq/lib/<platform>/` (not tracked) when the pack is made ready for use.

The arguments of the steps, as the description writes them:

- `{"stress_by_suffix": {…}}`: a table-driven stress rule: `vowels`, `monosyllable_unstressed` (words that carry no
  stress), `initial` (words stressed on the first syllable), `strip` (groups of suffixes, longest first, peeled from the end
  of the word, optionally repeated: stress falls on the last syllable of what remains), `min_stem_vowels`, `spelling` (letters of another script to the letters of the lists, one letter each: a word in either script takes the same rule; an empty string drops the sign), `stems` (a word's stressed syllable by its beginning, syllables from 1; the longest matching stem wins), `names` (`endings` and `after`: a capitalised word ending in one of `endings`, then perhaps one of `after`, is stressed on the syllable before the ending: surnames in -ov, -ev), `lengthen` (how many times longer the vowel stressed by `stems` or `names` is said: the speaker seldom made such a stress, and the mark alone is too little for the voice; from 1 to 3, read by the engine through `Utterance::segment_length`). This is the Uzbek
  stress rule; its step is marked `"option": "stress"` and lives in `final`.
- `{"stress_by_length": {…}}`: the "stress" of a syllable is its long vowel, for voices trained with it (the option `length`, off by default): `flag` (the flag of the pack that marks a long vowel), `words` (the long syllables of a word, counted from 1), `spelling` and `drop` (signs left out of a word before it is looked up).

## For training voices

`notiq/phones.toml` of Uzbek-bin is the table of the pack's phones in the symbols the networks of Notiq TTS share between
languages; `notiq/samples.txt` holds the sentences a newly made voice is checked on. RHVoice does not read the folder `notiq/`.
