# The RHVoice Uzbek language pack with the changes of Notiq

The Uzbek language pack is a work of the RHVoice project. This repository holds it as Notiq TTS uses it, built again
with our changes; it is not a pack of our own:

- the sources of the pack (`*.foma`), taken at commit `d3861db` of
  [RHVoice/Uzbek-src](https://github.com/RHVoice/Uzbek-src) (developed by Non-Routine LLC by order and at the expense of
  the Center of Blind Youth of Tashkent), with our edits on top (the commit after `d3861db`);
- the compiled pack, kept in the repository [Uzbek-bin](https://github.com/Notiq-labs/Uzbek-bin): the compiled pack of
  [RHVoice/Uzbek-bin](https://github.com/RHVoice/Uzbek-bin) at commit `b72b4c5`, with six transducers made again from the
  edited sources (`g2p`, `gpos`, `lseq`, `numbers`, `spell`, `tok`) and a short user dictionary
  (`userdict/src/dict.txt` of Uzbek-bin).

The pack and our edits are under the license of the original pack: GNU LGPL 2.1 or later (`LICENSE.md`).

## What we changed

In the rules (`g2p.foma`, `lseq.foma`, `numbers.foma`, `spell.foma`, `tok.foma`), every change with a comment saying
what it fixes:

- the front and the back i: next to ng, the ordinal -inchi, next to m and n, next to the deep consonants q, gh, x,
  before y and in the syllable before a front i + y;
- letter names: a consonant with the back i after it, a vowel letter by its own long sound;
- numbers with a decimal point;
- the tokenizer.

In the dictionary: words that the rules read wrong (the front and the back i of loanwords, `Rossiya`, `progress`,
`portfel` with a, the abbreviations `mln`, `mlrd`, `trln`).

Parts of speech (`gpos.foma`): the original marks every word as a content word. Now 102 function words carry their
part: conjunctions (`va`, `ham`, `hamda`, `yoki`, `lekin`, `chunki`, `yaʼni`, `shuningdek`…), postpositions (`bilan`,
`uchun`, `kabi`, `haqida`, `boʻyicha`, `koʻra`, `tomonidan`, `davomida`…), particles (`faqat`, `hatto`, `esa`, `deb`,
`emas`…) and modal words (`albatta`, `ehtimol`, `kerak`, `lozim`, `mumkin`…), as the Tatar pack does it (tags `conj`,
`post`, `part`, `mod`); each word in Latin with every apostrophe sign and in Cyrillic. The voices see the part of speech of
a word and of its neighbours.

Stress marked in the text (`notiq/pipeline.json`: `"stress_marks": true`; `notiq/steps/stress.cpp`): with the setting
`stress_marker` (for example `+`), a marker before a vowel letter makes that syllable the stressed one (`k+itob`,
`maʼl+umot`, `Қ+орақалпоғистон`); the stress rule of the pack keeps such a stress, and a stress given by the dictionary,
as it is. Without the setting the text is read as before.

Stress dictionary (`notiq/pipeline.json`: `stress_by_suffix.words`): 1319 whole words stressed as live speakers stress them,
checked before the stems and the endings.

The front i of the adjective suffix -li at the end of a word (`mazali`, `kuchli`, `chiroyli`: `g2p.foma`, rule `LiRule`), as live
speakers say it; the possessive of a stem in -l (`qoʻli`, `yoʻli`, `kanali`), names in -ali, -quli, -oʻgʻli, short words (`yili`,
`tili`, `ahli`) and a few others (`mayli`, `sababli`, `tufayli`, `deyarli`) keep the back i (the dictionary). The dictionary holds these
words with every apostrophe sign (`qo'li`, `qoʻli`, `qo‘li`) and in Cyrillic (`қўли`, `йўли`, `йили`): before 2026-12-14 only the
spelling with the straight apostrophe was there, and the other spellings were read with the front i.

Labels (`labelling.xml`): the type of the sentence (`utt_type`: `s` a statement, `q` a question, `e` an exclamation) in the place
the labels had empty.

Russian loanwords (337 stems, in Latin and in Cyrillic): a soft t before e and i is read ts and a soft d is read dz
(`prezident`, `statistika`, `profilaktika`, `direktor`, `telefon`), as speakers of Uzbek say them; a hard one stays
(`internet`, `model`). Which t and d are soft is taken from the reading of the word in Russian. Native words are not touched.

## Build

`tools/build.sh` makes the six transducers from the sources (`src/scripts/Uzbek`) into a checkout of Uzbek-bin next to this
repository (needs foma and Python 3);
`tools/att2bin.py` writes the binary transducer format. The other files of the compiled pack are kept as they are.

## One list of words for every script

The words whose reading the rules cannot guess (the front and the back i, a t read as ts, the fricative j) were entries of
the user dictionary. The dictionary matches letters, so an entry held for one spelling only: a word had to be written
again in Cyrillic, with every apostrophe sign, and would have to be written once more in the alphabet of 2026; many were
written in one script only, and some disagreed between the scripts.

- `src/lexicon/lexicon.txt`: the list, one entry for a word, in the notation of the user dictionary
  (`(a=b)`, `*` for any ending, `~` the front i and the fricative j, `^` the back i). An entry may be written in any script.
- `tools/gen-lexicon.py` makes `src/scripts/Uzbek/lexicon.foma` from it (`tools/build.sh` runs it).
- `g2p.foma`, `Lexicon`: the word that is read and the entries are both brought to one spelling by their sounds, and the
  entry is matched there: a whole word first, then the longest beginning. It stands between the letters-to-sounds step
  and the rules of i. A word reads the same in Latin with any apostrophe sign, in Cyrillic and in the alphabet of 2026.
- `tools/check-lexicon.py`: every word of the list gets exactly one reading (two entries that disagree fail here).
- The user dictionary keeps only what the list cannot say: a stressed syllable (`/2`), a rewriting with a sign of its
  own, the abbreviations (`mln`, `mlrd`, `trln`).
- Nine entries that lost to a twin with another reading were dropped (the reading the pack gave before is kept):
  `meditsina`, `tufayli`, `lili`, `statistika`, `milliard`, `terrorizm` in one of their two forms. Two entries written with
  letters of both scripts by mistake (`bitta`, `amir`) were corrected. Five entries that could not be read as entries
  were left out: `hal(i=i~ma*`, `komi=i~)la*`, `b(i=i^=sot`, `кварт(и=и)ра*`, `расм(и=и)м`.
- The price: `g2p.fst` is 12.9 MB instead of 1.2 MB (0.7 MB compressed).

What changes in the reading. In Latin, 147 of 48,287 words of our texts: the words that had an entry only in Cyrillic
(`video`, `majlis`, `mexanizm`, `zamin`, `karim`, `filial`, `hisobchi`, `litsey`, `tsivilizatsiya`, `univermag`) now take it.
In Cyrillic, 26 of 6,053: the words that had an entry only in Latin (`машина`, `бино`, `масжид`, `милиционер`).

## Other rules

- `g2pMap.foma`: `n` before `g` with its sign is `n` and the sound of that letter (`boshlang'ich`, `yong'oq`: 83 words of
  our texts), not the sound of `ng` and a glottal stop. Cyrillic and the alphabet of 2026 were read so already.
- `g2p.foma`, `markYVowelLetters`: the Cyrillic `е` is `ye` after `ъ` and `ь` too (`съезд`, `объект`, `премьер`); it
  was a glottal stop and `e`.
