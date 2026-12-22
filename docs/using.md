# Using the SDK

    clang --target=i8086-unknown-cpm -Os hello.c -o hello.cmd
    clang --target=i8086-unknown-cpm -mcmodel=tiny -Os hello.c -o hello.cmd

The sysroot is `--sysroot=DIR`, or `i8086-cpm/` next to clang's `bin/`.
Build it with [`build-sysroot.sh`](../build-sysroot.sh) (it needs meson,
ninja, and checkouts of clang-retro/llvm and clang-retro/picolibc).

The driver compiles to OMF objects, links them with omf-ld (lld) as a DOS
`.COM` file (tiny) or `.EXE` file (small), and converts that to a `.CMD`
file with `llvm-exe2cmd`:

- **small** (the default): a code group of up to 64 KiB and a data group
  of up to 64 KiB holding the data, the BSS, the stack and the heap. The
  base page is at `DS:0000`.
- **tiny**: the 8080 model, one group of up to 64 KiB for everything, with
  `CS = DS = ES`, the base page at offset 0 and the program at `0100h`,
  just as in a `.COM` file.

CP/M-86 1.1 cannot relocate segment addresses in a program, so the other
memory models (and `__far` data with a segment fixed at link time) are not
available; `llvm-exe2cmd` refuses a program with segment relocations.
Code is for the 8086, which runs on every PC.

## C programs

- `main(argc, argv)` gets the command tail, split at spaces. CP/M has
  made it upper case already. `argv[0]` is `""`.
- The heap is the rest of the data group (64 KiB at most), as CP/M-86
  allocated it. `malloc` and `sbrk` work in it. The stack is 4 KiB.
- `exit(status)` returns to the CCP, and sets the program return code
  (BDOS 108) on CP/M-86 Plus: 0, or `FF00h | status`.
- Files: `fopen`, `open`, `read`, `write`, `lseek`, `stat`, `rename`,
  `remove`/`unlink` and `access` work on CP/M files (`B:NAME.TYP`, any
  case) through FCBs and random records. Text mode is the default
  (`_fmode = O_TEXT`): `\n` is written as CR LF, CR LF reads as `\n`, and
  `^Z` ends a text file. Open with `"rb"`/`"wb"` or `O_BINARY` for binary
  files. CP/M keeps sizes in 128-byte records, so a binary file's size is
  a multiple of 128.
- The device names `CON:`, `LST:` (or `PRN:`), `PUN:` (or `AUX:`, the
  auxiliary output), `RDR:` (the auxiliary input) and `NUL:` open the
  CP/M devices.
- `stdin` reads lines with BDOS function 10 (with CP/M's line editing); a
  line holding `^Z` is the end of the input. `stdout` and `stderr` are the
  console.
- `chdir("B:")` changes the default drive. There are no directories:
  `mkdir` fails with `ENOSYS`.
- `time` and `clock_gettime` read the clock on CP/M-86 Plus (BDOS 105);
  CP/M-86 1.1 has none, and they fail with `ENOSYS`.
- `<cpm.h>` declares `bdos(fn, dx)` (as in BDS C and Aztec C), names
  and data structures for all BDOS functions, `bios()`, the BDOS version,
  the base page, and `getch`, `getche`, `kbhit`, `putch` and `cputs`.
  Refer to [The `<cpm.h>` header](cpm-h.md).
- C++ is compiled without exceptions and RTTI by default. Refer to
  [C++ programs](cxx.md).
