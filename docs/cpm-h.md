# The `<cpm.h>` header

`<cpm.h>` gives the CP/M programming interface to C programs. It is the
same for CP/M-86 and CP/M-80.

## BDOS calls

- `bdos(fn, dx)` calls BDOS function `fn` with the parameter in DX (DE
  on CP/M-80). It returns AX (BA on CP/M-80). Byte results are in the low
  byte. An address parameter is an offset in DS on CP/M-86.
- `bdos_es(fn, dx)` calls the BDOS and returns a full address: ES:BX on
  CP/M-86, with the segment in the high 16 bits, and HL on CP/M-80. Use
  it for functions 27, 31 and 52. `CPM_SEG(a)` and `CPM_OFF(a)` give the
  two parts.
- `cpm_farcopy(dst, a, n)` copies `n` bytes from the full address `a` to
  `dst`.

The `BDOS_` macros give the function numbers of CP/M 2.2, CP/M-86 1.1
and CP/M 3, for example `BDOS_OPEN` (15) and `BDOS_DPB_ADDR` (31). The
header comments give the systems that have each function.

## Data structures

| Structure           | Use                                             |
|---------------------|-------------------------------------------------|
| `struct cpm_fcb`    | File control block, 36 bytes                    |
| `struct cpm_dir`    | Directory entry from Search for First and Next  |
| `struct cpm_dpb`    | Disk parameter block (function 31)              |
| `struct cpm_dat`    | Date and time (functions 104 and 105)           |
| `struct cpm_scbpb`  | System control block parameters (function 49)   |
| `struct cpm_pfcb`   | Parse Filename parameters (function 152)        |
| `struct cpm_ccb`    | Print Block and List Block (functions 111, 112) |
| `struct cpm_rsxpb`  | RSX call parameters (function 60)               |
| `struct cpm_mcb`    | CP/M-86 memory control block (functions 53-58)  |
| `struct cpm_biosd`  | CP/M-86 BIOS call descriptor (function 50)      |
| `struct cpm_biospb` | CP/M 3 BIOS parameter block (function 50)       |

`CPM_FCB1`, `CPM_FCB2` and `CPM_BUFF` are the addresses of the default
FCBs and of the default DMA buffer in the base page. `CPM_RECORD` is 128.

## BIOS calls

- `bios(fn, bc, de)` calls BIOS entry point `fn` with BC (CX) and DE
  (DX). It returns A (AX on CP/M-86).
- `biosh(fn, bc, de)` does the same, but returns HL (BX on CP/M-86). Use
  it for `BIOS_SELDSK` and `BIOS_SECTRAN`.

On CP/M-86 and CP/M 3, these functions use BDOS function 50. On CP/M 2.2,
they call the BIOS jump vector. The two functions also set A to the low
byte of BC.

The `BIOS_` macros give the entry numbers. The numbers are not the same
on all systems:

- For CP/M-86, entries 0 to 20, from `BIOS_BOOT` (INIT) to `BIOS_SETIOB`.
- For CP/M-80, entries 0 to 30, from `BIOS_BOOT` to `BIOS_USERF`. Entries
  17 to 30 are in CP/M 3 only.

## Console functions

`getch`, `getche`, `kbhit`, `ungetch`, `putch` and `cputs` do console
I/O without line editing or echo, with BDOS function 6.

## Other names

- `_cpm_version` is the BDOS version (function 12), read at startup.
- `_cpm_base_page` is the base page.
