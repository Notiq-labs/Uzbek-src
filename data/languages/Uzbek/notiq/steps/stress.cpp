// The steps of this language that the rule language of descriptions cannot say (include/notiq_step.h).
//
//   stress_by_suffix   the stress of a word by its endings: the last syllable, except the words and endings the description lists
//   stress_by_length   the "stress" of a syllable is its long vowel: the vowel the pack flags and the syllables a word lists
//
// Every list (words, endings, letters) is in the description; nothing of the language is written here.
#define NTA_STEP_LIBRARY_SOURCE
#include "notiq_step.h"

#include <algorithm>
#include <map>
#include <set>
#include <utility>
#include <vector>

namespace {

using nta_step::Arg;
using nta_step::Item;
using nta_step::Utt;

std::string one(char32_t c) { std::string s; nta_step::encode(c, s); return s; }

// "spelling": letters of another script to those of the lists; a key is one letter
std::map<char32_t, std::string> spelling_of(const Arg& a, const char* step) {
  std::map<char32_t, std::string> out;
  if (const Arg v = a.find("spelling"))
    for (size_t i = 0; i < v.size(); ++i) {
      if (v.note(i)) continue;
      const std::u32string k = nta_step::decode(v.key(i));
      if (k.size() != 1) throw std::runtime_error(std::string(step) + ": a key of spelling is one letter: " + v.key(i));
      out[k[0]] = v.item(i).str();
    }
  return out;
}

void lengthen(Item syl, double f) {                                  // the vowel of a syllable f times as long (the engine reads "length")
  if (!syl || f == 1.0) return;
  for (Item seg = syl.first(); seg; seg = seg.next())
    if (seg.eval("ph_vc", "-") == "+") { char lb[32]; std::snprintf(lb, sizeof lb, "%g", f); seg.set("length", lb); break; }
}

// spelling: letters of another script to those of the lists; stems: a word's stressed syllable (1: the first) by its
// beginning; names: a capitalised word ending in one of the endings (then one of "after") is stressed before the ending;
// lengthen: the vowel stressed by stems or names, times this; lengthen_after: a pair of words read long
struct BySuffix : nta_step::Step {
  std::set<char32_t> vowels;
  std::set<std::string> mono, initial;
  std::vector<std::pair<std::vector<std::string>, bool> > strip;
  long long minv = 1;
  std::map<char32_t, std::string> spelling;
  std::map<std::string, long long> stems, words;
  std::vector<std::string> name_endings;
  std::set<std::string> name_after;
  double lengthen_stem = 1.0;
  std::map<std::string, std::map<std::string, std::pair<double, double> > > lengthen_after;

  explicit BySuffix(const Arg& a) {
    if (const Arg v = a.find("vowels")) for (char32_t c : nta_step::decode(v.str())) vowels.insert(c);
    if (const Arg v = a.find("monosyllable_unstressed")) for (size_t i = 0; i < v.size(); ++i) mono.insert(v.item(i).str());
    if (const Arg v = a.find("initial")) for (size_t i = 0; i < v.size(); ++i) initial.insert(v.item(i).str());
    if (const Arg v = a.find("strip"))
      for (size_t i = 0; i < v.size(); ++i) {
        const Arg g = v.item(i), sx = g.at("suffixes");
        std::vector<std::string> suf;
        for (size_t k = 0; k < sx.size(); ++k) suf.push_back(sx.item(k).str());
        strip.push_back(std::make_pair(suf, g.find("repeat").flag()));
      }
    if (const Arg v = a.find("min_stem_vowels")) minv = static_cast<long long>(v.num());
    spelling = spelling_of(a, "stress_by_suffix");
    if (const Arg v = a.find("names")) {
      const Arg e = v.at("endings");
      for (size_t i = 0; i < e.size(); ++i) name_endings.push_back(e.item(i).str());
      name_after.insert("");
      if (const Arg af = v.find("after")) for (size_t i = 0; i < af.size(); ++i) name_after.insert(af.item(i).str());
    }
    if (const Arg v = a.find("lengthen_after"))
      for (size_t i = 0; i < v.size(); ++i) {
        if (v.note(i)) continue;
        const Arg second = v.item(i);
        for (size_t k = 0; k < second.size(); ++k) {
          const Arg f = second.item(k);
          if (f.size() != 2 || f.item(0).num() < 1.0 || f.item(0).num() > 3.0 || f.item(1).num() < 1.0 || f.item(1).num() > 3.0)
            throw std::runtime_error("stress_by_suffix: lengthen_after takes two factors from 1 to 3");
          lengthen_after[v.key(i)][second.key(k)] = std::make_pair(f.item(0).num(), f.item(1).num());
        }
      }
    if (const Arg v = a.find("lengthen")) { lengthen_stem = v.num(); if (lengthen_stem < 1.0 || lengthen_stem > 3.0) throw std::runtime_error("stress_by_suffix: lengthen is from 1 to 3"); }
    if (const Arg v = a.find("words"))
      for (size_t i = 0; i < v.size(); ++i) {
        if (v.note(i)) continue;
        const long long n = static_cast<long long>(v.item(i).num());
        if (n < 1) throw std::runtime_error("stress_by_suffix: a word's syllable counts from 1: " + v.key(i));
        words[plain(v.key(i))] = n;
      }
    if (const Arg v = a.find("stems"))
      for (size_t i = 0; i < v.size(); ++i) {
        if (v.note(i)) continue;
        const long long n = static_cast<long long>(v.item(i).num());
        if (n < 1) throw std::runtime_error("stress_by_suffix: a stem's syllable counts from 1: " + v.key(i));
        stems[v.key(i)] = n;
      }
  }

  static std::string plain(const std::string& s) {                 // every apostrophe sign as one, for the words list
    std::string o;
    for (char32_t c : nta_step::decode(s)) o += (c == U'\u02BB' || c == U'\u02BC' || c == U'\u2018' || c == U'\u2019' || c == U'`') ? std::string("'") : one(c);
    return o;
  }
  long long count(const std::string& s) const { long long n = 0; for (char32_t c : nta_step::decode(s)) if (vowels.count(c)) ++n; return n; }
  static bool ends_with(const std::string& s, const std::string& e) { return s.size() >= e.size() && s.compare(s.size() - e.size(), e.size(), e) == 0; }

  void run(Utt& u) const override {
    std::string prev_nm; Item prev_syl;                              // the word before, respelled, and its stressed syllable (for lengthen_after)
    for (Item w = u.first("SylStructure"); w; w = w.next()) {
      if (!w.first()) continue;
      std::vector<Item> syls;
      for (Item s = w.first(); s; s = s.next()) syls.push_back(s);
      const std::string written = w.name();
      std::string nm;                                                // the word in the letters of the lists (a word in another script is respelled)
      for (char32_t c : nta_step::decode(written)) { auto it = spelling.find(c); if (it != spelling.end()) nm += it->second; else nm += one(c); }
      const std::string before = prev_nm; const Item before_syl = prev_syl; prev_nm = nm; prev_syl = Item();
      const long long n = static_cast<long long>(syls.size());
      { std::string sp; const Item wt = w.as("TokStructure");                // a stress the text marks (k+itob) or the dictionary gives: kept as it is
        if (w.get("stress_pattern", sp) || (wt && wt.parent() && wt.parent().get("stress_pattern", sp))) {
          for (long long i = 0; i < n; ++i) if (syls[static_cast<std::size_t>(i)].eval("stress", "0") == "1") prev_syl = syls[static_cast<std::size_t>(i)];
          continue;
        } }
      long long idx, stem_syl = 0; std::size_t stem_len = 0;
      { auto wd = words.find(plain(nm)); if (wd != words.end() && wd->second <= n) { idx = wd->second - 1; for (long long i = 0; i < n; ++i) syls[static_cast<std::size_t>(i)].set("stress", i == idx ? "1" : "0"); prev_syl = syls[static_cast<std::size_t>(idx)]; continue; } }   // the whole word as the speakers say it
      for (const auto& s : stems)                                    // the longest stem the word begins with
        if (s.first.size() > stem_len && nm.compare(0, s.first.size(), s.first) == 0) { stem_len = s.first.size(); stem_syl = s.second; }
      if (stem_syl == 0 && !name_endings.empty() && n >= 2) {      // a name (capitalised): the syllable before the ending
        std::string cn;
        const std::u32string c32 = w.get("cname", cn) ? nta_step::decode(cn) : std::u32string(), n32 = nta_step::decode(written);
        if (!c32.empty() && !n32.empty() && c32[0] != n32[0])
          for (const std::string& e : name_endings)
            for (const std::string& a : name_after) {
              const std::string tail = e + a;
              if (nm.size() > tail.size() && ends_with(nm, tail)) {
                const long long v = count(nm.substr(0, nm.size() - tail.size()));
                if (v >= 1 && v < n) { stem_syl = v; break; }
              }
            }
      }
      if (stem_syl > 0) idx = std::min(stem_syl, n) - 1;
      else if (n == 1) idx = mono.count(nm) ? -1 : 0;
      else if (initial.count(nm)) idx = 0;
      else {
        std::string stem = nm;
        long long tail = 0;
        for (const auto& group : strip) {
          bool again = true;
          while (again) {
            again = false;
            for (const std::string& e : group.first) {
              if (ends_with(stem, e) && count(stem.substr(0, stem.size() - e.size())) >= minv) {
                stem = stem.substr(0, stem.size() - e.size());
                tail += count(e);
                again = group.second;
                break;
              }
            }
          }
        }
        idx = n - 1 - tail;
        if (idx < 0) idx = 0;
        if (idx >= n) idx = n - 1;
      }
      for (long long i = 0; i < n; ++i) syls[static_cast<std::size_t>(i)].set("stress", i == idx ? "1" : "0");
      if (idx >= 0) prev_syl = syls[static_cast<std::size_t>(idx)];
      { auto la = lengthen_after.find(before);
        if (la != lengthen_after.end()) { auto lb = la->second.find(nm); if (lb != la->second.end()) { lengthen(before_syl, lb->second.first); lengthen(prev_syl, lb->second.second); } } }
      if (stem_syl > 0 && idx >= 0) lengthen(syls[static_cast<std::size_t>(idx)], lengthen_stem);   // a stress the speaker's own words seldom have: its vowel longer
    }
  }
};

// spelling as above; drop: signs left out of a word before it is looked up; flag: the flag of the pack that marks a long
// vowel; words: the long syllables of a word, counted from 1
struct ByLength : nta_step::Step {
  std::map<char32_t, std::string> spelling;
  std::set<char32_t> drop;
  std::string flag;
  std::map<std::string, std::set<long long> > words;

  explicit ByLength(const Arg& a) {
    spelling = spelling_of(a, "stress_by_length");
    if (const Arg v = a.find("drop")) for (char32_t c : nta_step::decode(v.str())) drop.insert(c);
    if (const Arg v = a.find("flag")) flag = v.str();
    if (const Arg v = a.find("words"))
      for (size_t i = 0; i < v.size(); ++i) {
        if (v.note(i)) continue;
        const Arg list = v.item(i);
        for (size_t k = 0; k < list.size(); ++k) {
          const long long x = static_cast<long long>(list.item(k).num());
          if (x < 1) throw std::runtime_error("stress_by_length: syllables count from 1: " + v.key(i));
          words[v.key(i)].insert(x);
        }
      }
  }

  void run(Utt& u) const override {
    const std::string flag_feature = "ph_flag_" + flag;
    for (Item w = u.first("SylStructure"); w; w = w.next()) {
      if (!w.first()) continue;
      std::string key;
      for (char32_t c : nta_step::decode(w.name())) {
        if (drop.count(c)) continue;
        auto it = spelling.find(c);
        const std::string s = it != spelling.end() ? it->second : one(c);
        for (char32_t d : nta_step::decode(s)) if (!drop.count(d)) key += one(d);
      }
      auto listed = words.find(key);
      long long k = 0;
      for (Item syl = w.first(); syl; syl = syl.next()) {
        ++k;
        bool is_long = listed != words.end() && listed->second.count(k);
        if (!is_long && !flag.empty())
          for (Item seg = syl.first(); seg; seg = seg.next()) { std::string f; if (seg.get(flag_feature.c_str(), f) && f == "1") { is_long = true; break; } }
        syl.set("stress", is_long ? "1" : "0");
      }
    }
  }
};

}  // namespace

NTA_STEPS_BEGIN
  NTA_STEP("stress_by_suffix", BySuffix)
  NTA_STEP("stress_by_length", ByLength)
NTA_STEPS_END
