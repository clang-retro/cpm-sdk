# CP/M SDK documentation

## Contents of the SDK

For CP/M-86, the SDK has these parts:

- The C library. This is [picolibc](https://github.com/clang-retro/picolibc)
  with a CP/M-86 layer. The layer has the startup code, the command line,
  `malloc`, files through FCBs, the console and the other CP/M devices.
  The compiler-rt builtins are also in the sysroot. The sysroot has
  libraries for the tiny (8080) and small memory models.
- The C++ library. This is libc++ and libc++abi from LLVM, with C++26
  features. Refer to [C++ programs](cxx.md).
- `<cpm.h>`. This header has `bdos()` and `bios()`, names and data
  structures for all BDOS calls, and console functions in the conio
  style.
- `cpm86run`. This CP/M-86 emulator runs programs in tests on Linux and
  macOS.
- Scripts that run programs on CP/M-86 1.1 from Digital Research in QEMU.
- Examples.

For CP/M-80, refer to [CP/M-80](cpm80.md).

## Pages

- [Using the SDK](using.md): the memory models and C programs.
- [C++ programs](cxx.md): libc++, C++26, and what fits in 64 KiB.
- [The `<cpm.h>` header](cpm-h.md): BDOS and BIOS calls and the CP/M
  data structures.
- [Running programs](running.md)
- [Tests](testing.md)
- [CP/M-80](cpm80.md): the Z80, 8080 and 8085 targets.
- [Completeness](completeness.md): how much of the CP/M interface the
  SDK covers, and how to measure it.
- [License](license.md): the licenses of the SDK and of the programs
  that you build.
