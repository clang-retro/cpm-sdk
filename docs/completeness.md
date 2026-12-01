# Completeness

Completeness is the part of the CP/M programming interface that the SDK
gives to C programs. The reference is the interface that Digital Research
documents for the systems that the SDK supports: CP/M 2.2, CP/M-86 1.1
and CP/M 3.

Last measurement: **20%** (22 of 110 items), with
clang-retro/picolibc `a2443ec`.

| Area              | Items | Covered | Percentage |
|-------------------|------:|--------:|-----------:|
| BDOS functions    |    75 |      22 |        29% |
| BIOS entry points |    35 |       0 |         0% |
| Total             |   110 |      22 |        20% |

## Reference

The reference has two lists:

- [`tools/completeness/bdos.txt`](../tools/completeness/bdos.txt): the
  BDOS functions of CP/M 2.2, CP/M-86 1.1 and CP/M 3. Each function number
  counts one time. Function 59 is "Program Load" on CP/M-86 1.1 and "Load
  Overlay" on CP/M 3. It counts as one item.
- [`tools/completeness/bios.txt`](../tools/completeness/bios.txt): the
  BIOS entry points of the same systems. The entry numbers are not the
  same on all systems, thus the tool finds an entry by its name. The two
  reserved entries of CP/M 3 are not in the list.

MP/M and Concurrent CP/M functions are not in the reference.

## Rules

An item is covered when one of these conditions is true:

1. A BDOS function is covered when the CP/M layer of picolibc
   (`libos/cpm86` and `libos/cpm80`) uses a `BDOS_` macro with the
   function number. The macro must be in a line that is not its `#define`.
   Thus a C library function (for example `open`, `time` or `getch`) does
   the work of the BDOS function.
2. A BDOS function is covered when the public header `<cpm.h>` defines a
   `BDOS_` macro with the function number.
3. A BIOS entry point is covered when `<cpm.h>` defines a `BIOS_` macro
   with the name of the entry point, for example `BIOS_CONST`.

The generic `bdos(fn, dx)` function can call all BDOS functions. It does
not cover a function by itself, because it gives no name, no type and no
data structure for the function. If it did, all BDOS functions would be
covered and the measurement would give no information.

The percentage of each area is the covered items divided by the items in
the area. The total is all the covered items divided by all the items.
Each item has the same weight. The tool rounds down to a whole number.

CP/M-80 and CP/M-86 use the same C sources in picolibc. Thus the result
is the same for the two systems.

## How to measure

Get a checkout of clang-retro/picolibc. Then do this command:

    tools/completeness.py PICOLIBC_SRC

To see the status of each item, add `--list`:

    tools/completeness.py --list PICOLIBC_SRC

When the result changes, update the table above and the percentage in
[README.md](../README.md).

## Items that are not covered

These are the most important items that are not covered:

- Console: functions 1, 9 and 11 (and 109 to 112 on CP/M 3). Programs
  can use `bdos()`, `getch`, `kbhit` and `cputs` for them.
- Files: sequential read and write (20 and 21), search for next (18), file
  attributes (30), user numbers (32) and the CP/M 3 file functions (41 to
  48, 98 to 103). picolibc uses random records for all file access.
- Disks: the login, read-only and allocation vectors and the disk
  parameter block (24, 27 to 29, 31). On CP/M-86, functions 27 and 31
  give an address in ES:BX, and `bdos()` gives only AX.
- Memory and programs on CP/M-86 (51 to 59). The C library uses the data
  group that CP/M-86 gives to the program.
- The BIOS. The SDK has no `bios()` function and no BIOS macros.
