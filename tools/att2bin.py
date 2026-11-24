#!/usr/bin/env python3
"""Our own writer (and reader) of the binary FST format of RHVoice; no RHVoice script is used.

    att2bin.py part1.att [part2.att ...] out.fst     AT&T text (foma: "write att") -> binary

Format (big-endian), per part: u16 number of symbols; the names of the symbols with ids 2.. as u8 length + UTF-8;
u32 number of states; per state u8 final, u32 number of arcs, arcs (u32 target, u16 input, u16 output) sorted by
input symbol (stable). After the first part: u8 number of further parts, then the parts.
Symbol ids: 0 = epsilon "@0@", 1 = "@_IDENTITY_SYMBOL_@" and "@_UNKNOWN_SYMBOL_@"; "#xHH" is unescaped to a
character as RHVoice's att2bin does (its pattern takes decimal digits only, read as hexadecimal).
"""
import re
import struct
import sys


def read_att(path):
    symbols = {"@0@": 0, "@_IDENTITY_SYMBOL_@": 1, "@_UNKNOWN_SYMBOL_@": 1}
    states = []

    def state(i):
        while len(states) <= i:
            states.append([False, []])
        return states[i]

    def sym(name):
        m = re.match(r"^#x(\d+)$", name)
        if m:
            name = chr(int(m.group(1), 16))
        if name not in symbols:
            symbols[name] = max(symbols.values()) + 1
        return symbols[name]

    with open(path, encoding="utf-8") as f:
        for line in f:
            parts = line.split()
            if not parts:
                continue
            src = state(int(parts[0]))
            if len(parts) == 1:
                src[0] = True
            else:
                dest = int(parts[1])
                state(dest)
                src[1].append((dest, sym(parts[2]), sym(parts[3])))
    for s in states:
        s[1].sort(key=lambda a: a[1])
    return symbols, states


def write_part(f, symbols, states):
    names = sorted((p for p in symbols.items() if p[1] > 1), key=lambda p: p[1])
    f.write(struct.pack(">H", len(names)))
    for name, _ in names:
        b = name.encode("utf-8")
        f.write(struct.pack(">B", len(b)) + b)
    f.write(struct.pack(">I", len(states)))
    for final, arcs in states:
        f.write(struct.pack(">BI", 1 if final else 0, len(arcs)))
        for dest, i, o in arcs:
            f.write(struct.pack(">IHH", dest, i, o))


def convert(att_paths, out_path):
    parts = [read_att(p) for p in att_paths]
    with open(out_path, "wb") as f:
        write_part(f, *parts[0])
        if len(parts) > 1:
            f.write(struct.pack(">B", len(parts) - 1))
            for p in parts[1:]:
                write_part(f, *p)



if __name__ == "__main__":
    if len(sys.argv) < 3:
        sys.exit("usage: att2bin.py part1.att [part2.att ...] out.fst")
    convert(sys.argv[1:-1], sys.argv[-1])
