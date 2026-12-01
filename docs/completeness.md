# Completeness

Completeness is the part of the CP/M programming interface that the SDK
gives to C programs. The reference is the interface that Digital Research
documents for the systems that the SDK supports: CP/M 2.2, CP/M-86 1.1
and CP/M 3.

Last measurement: **100%** (110 of 110 items), with
clang-retro/picolibc `ffd193c`.

| Area              | Items | Covered | Percentage |
|-------------------|------:|--------:|-----------:|
| BDOS functions    |    75 |      75 |       100% |
| BIOS entry points |    35 |      35 |       100% |
| Total             |   110 |     110 |       100% |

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
   with the name of the entry point, for example `BIOS_CONST`, and
   declares `bios()`. A name without a function to call the BIOS does
   not cover an entry point.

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

## Limits

A covered item has a name, a data structure when the function needs one,
and a function that calls it correctly. This does not mean that the SDK
tests each item. The test [`tests/cpmapi.c`](../tests/cpmapi.c) calls
these items on cpm86run, on CP/M-86 1.1 in QEMU and on ntvcm:

- BDOS functions 2, 9, 11, 15, 16, 17, 19, 20, 21, 22, 26, 31, 33, 36 and
  52 (52 on CP/M-86 only).
- The BIOS entry points CONOUT and CONST.

The C library tests the other functions that it uses. The emulators do
not have CP/M 3, thus the CP/M 3 functions are not tested.

These items have special conditions:

- On CP/M-86, functions 27, 31 and 52 give an address in ES:BX. Use
  `bdos_es()` and `cpm_farcopy()` for them.
- The BIOS entry numbers of CP/M-86 and CP/M-80 are not the same.
  `<cpm.h>` gives the CP/M-86 entries for `i8086-unknown-cpm` and the
  CP/M 2.2 and CP/M 3 entries for the CP/M-80 targets.
- `bios()` sets A to the low byte of BC, because some CP/M 3 BIOS entries
  (for example SELMEM) use A.
