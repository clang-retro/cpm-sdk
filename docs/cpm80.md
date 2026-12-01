# CP/M-80

    clang --target=z80-unknown-cpm -Os hello.c -o hello.com
    clang --target=i8080-unknown-cpm -Os hello.c -o hello.com

The sysroots are `z80-cpm/` and `i8080-cpm/` next to clang's `bin/` (or
`--sysroot=DIR`). [`build-sysroot-80.sh`](../build-sysroot-80.sh) builds both
from the same checkouts. The C library is the same as for CP/M-86, with
picolibc's CP/M-80 startup code and BDOS call (`libos/cpm80`), so
everything under [C programs](using.md#c-programs) holds, with these differences:

- clang compiles to ELF objects, links them with `ld.lld` at `0100h`
  (`cpm80.ld` in the sysroot: the code, the read-only data and the data,
  then the BSS) and writes the `.COM` file with `llvm-objcopy`. There are
  no memory models.
- The stack starts at the top of the TPA (the BDOS address at `0006h`);
  the heap is everything from the end of the BSS to 2 KiB below it.
- `exit(status)` sets the program return code on CP/M 3 (BDOS 108).
  `time` reads the clock on CP/M 3 and MP/M (BDOS 105); CP/M 2.2 has none.
- `<cpm.h>`'s `bdos(fn, de)` calls `0005h` with the function in C and the
  parameter in DE, and returns BA (HL). `bios()` calls the BIOS jump
  vector on CP/M 2.2 and BDOS function 50 on CP/M 3.
- `int` is 16 bits, `long` 32 and `long long` 64. `float`, `double` and
  `long double` are all IEEE single precision, in software, as in most
  compilers for 8-bit processors: double precision is too big for a 64 KiB
  machine. (`-mdouble=64` makes `double` IEEE double, but the sysroots'
  library is built for 32-bit `double`.) BC and, on the Z80, IX (the frame
  pointer) are kept across calls; the 8080 code runs on the Z80 too.
- Sizes: a `puts` hello is about 7.5 KiB on the Z80 and 8.5 KiB on the
  8080, a `printf("%d")` one about 13.5 and 16 KiB (the compiler calls the
  integer printf when the format allows), and one that reads and prints
  floating point with `atof` and `printf("%g")` about 40 and 49 KiB.

[`tools/ntvcm`](../tools/ntvcm) is David Lee's CP/M 2.2 emulator, with the
Z80 and (`-8`) the 8080:

    make -C tools/ntvcm
    tools/ntvcm/ntvcm hello.com
    tools/ntvcm/ntvcm -8 hello.com

and the tests run in it on both processors:

    BIN=.../bin SYSROOTS=... tests/run-tests-80.sh
