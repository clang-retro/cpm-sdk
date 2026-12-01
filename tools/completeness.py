#!/usr/bin/env python3
# Measure how much of the CP/M programming interface the SDK covers.
#
#   tools/completeness.py [--list] PICOLIBC_SRC
#
# PICOLIBC_SRC is a clang-retro/picolibc checkout. The tool reads the
# reference lists in tools/completeness/ and the CP/M layer of picolibc
# (libos/cpm86 and libos/cpm80), and writes the coverage of each area and
# the total. With --list, it also writes the status of each item.
# docs/completeness.md gives the rules.
import argparse
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REF_DIR = os.path.join(HERE, "completeness")

DEFINE_RE = re.compile(r"^\s*#\s*define\s+((?:BDOS|BIOS)_[A-Z0-9_]+)\s+(\d+)\b", re.M)


# Read a reference list. Each line that is not empty and not a comment has
# tab-separated columns. Returns a list of column lists.
def read_reference(name):
    rows = []
    with open(os.path.join(REF_DIR, name), encoding="utf-8") as f:
        for line in f:
            line = line.rstrip("\n")
            if not line or line.startswith("#"):
                continue
            rows.append(line.split("\t"))
    return rows


# Read a source file as text. Returns an empty string if the file does
# not exist.
def read_text(path):
    try:
        with open(path, encoding="utf-8") as f:
            return f.read()
    except FileNotFoundError:
        return ""


# Find the source files of the CP/M layer in a picolibc checkout. Returns
# the path of the public header and a list of the other source files.
def layer_files(picolibc):
    header = os.path.join(picolibc, "libos", "cpm86", "cpm.h")
    if not os.path.isfile(header):
        sys.exit(f"completeness: {header} not found")
    sources = []
    for sub in ("cpm86", "cpm80"):
        d = os.path.join(picolibc, "libos", sub)
        for n in sorted(os.listdir(d)):
            p = os.path.join(d, n)
            if p != header and n.endswith((".c", ".h", ".S")):
                sources.append(p)
    return header, sources


# Find the BDOS functions that the C library calls. A function is called
# when a BDOS_* macro with its number is used in a line that is not the
# macro's #define. Returns a set of function numbers.
def bdos_used(sources, header):
    texts = [read_text(p) for p in sources]
    values = {}
    for t in texts + [read_text(header)]:
        for name, num in DEFINE_RE.findall(t):
            if name.startswith("BDOS_"):
                values[name] = int(num)
    used = set()
    for t in texts:
        for line in t.splitlines():
            if re.match(r"^\s*#\s*define\b", line):
                continue
            for name in re.findall(r"\bBDOS_[A-Z0-9_]+\b", line):
                if name in values:
                    used.add(values[name])
    return used


# Find the names that the public header <cpm.h> gives. Returns a set of
# BDOS function numbers (from BDOS_* macros) and a set of BIOS entry
# names (from BIOS_* macros). BIOS names count only when the header also
# declares bios(), because a name alone does not let a program call the
# BIOS.
def public_names(header):
    bdos, bios = set(), set()
    text = read_text(header)
    has_bios = re.search(r"\bbios\s*\(", text) is not None
    for name, num in DEFINE_RE.findall(text):
        if name.startswith("BDOS_"):
            bdos.add(int(num))
        elif has_bios:
            bios.add(name[len("BIOS_"):])
    return bdos, bios


# Calculate a percentage, rounded down to a whole number.
def percent(part, whole):
    return part * 100 // whole if whole else 0


# Parse the command line, measure the coverage and write the result.
def main():
    ap = argparse.ArgumentParser(description="Measure the CP/M API coverage of the SDK.")
    ap.add_argument("picolibc", help="clang-retro/picolibc checkout")
    ap.add_argument("--list", action="store_true", help="write the status of each item")
    args = ap.parse_args()

    header, sources = layer_files(args.picolibc)
    pub_bdos, pub_bios = public_names(header)
    lib_bdos = bdos_used(sources, header)

    bdos_ref = read_reference("bdos.txt")
    bios_ref = read_reference("bios.txt")
    bdos_ok = [r for r in bdos_ref if int(r[0]) in lib_bdos | pub_bdos]
    bios_ok = [r for r in bios_ref if r[0] in pub_bios]

    if args.list:
        print("BDOS functions:")
        for r in bdos_ref:
            mark = "yes" if r in bdos_ok else "no "
            print(f"  {mark} {int(r[0]):3d} {r[1]} ({r[2]})")
        print("BIOS entry points:")
        for r in bios_ref:
            mark = "yes" if r in bios_ok else "no "
            print(f"  {mark} {r[0]:8s} {r[1]} ({r[2]})")
        print()

    areas = [("BDOS functions", len(bdos_ok), len(bdos_ref)),
             ("BIOS entry points", len(bios_ok), len(bios_ref))]
    for name, ok, total in areas:
        print(f"{name:18s} {ok:3d} / {total:3d}  {percent(ok, total):3d}%")
    ok = sum(a[1] for a in areas)
    total = sum(a[2] for a in areas)
    print(f"{'Total':18s} {ok:3d} / {total:3d}  {percent(ok, total):3d}%")


if __name__ == "__main__":
    main()
