# The RHVoice Uzbek language pack with the changes of Notiq

The Uzbek language pack is a work of the RHVoice project. This repository holds it as Notiq TTS uses it, built again
with our changes; it is not a pack of our own:

- the sources of the pack (`*.foma`), taken at commit `d3861db` of
  [RHVoice/Uzbek-src](https://github.com/RHVoice/Uzbek-src) (developed by Non-Routine LLC by order and at the expense of
  the Center of Blind Youth of Tashkent), with our edits on top (the commit after `d3861db`);
- the compiled pack, kept in the repository [Uzbek-bin](https://github.com/Notiq-labs/Uzbek-bin): the compiled pack of
  [RHVoice/Uzbek-bin](https://github.com/RHVoice/Uzbek-bin) at commit `b72b4c5`, with five transducers made again from the
  edited sources (`g2p`, `gpos`, `lseq`, `numbers`, `spell`, `tok`) and our user dictionary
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

