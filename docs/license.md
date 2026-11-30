# License

Copyright (C) clang-retro contributors.

The SDK is free software under the Apache License v2.0 with LLVM
Exceptions (`Apache-2.0 WITH LLVM-exception`), the license of the LLVM
Project. The full text is in [LICENSE](../LICENSE). If you compile a
program with the SDK and parts of the SDK go into the program, the LLVM
exception lets you distribute the program without the notices that
sections 4(a), 4(b) and 4(d) of the license ask for.

These parts keep their own licenses:

- `tools/cpm86run` comes from [ntvdm](https://github.com/davidly/ntvdm) and
  `tools/ntvcm` from [ntvcm](https://github.com/davidly/ntvcm), both by
  David Lee under CC0. `tools/qemu/chainboot.S` is CC0 too.
- The C library's CP/M layers are in picolibc, under its BSD license.

## Programs you build

A program built with the SDK contains only the sysroot's libraries, none of
the SDK's own code:

- picolibc (`crt0`, `libc.a`): BSD-style licenses. If you ship a program in
  binary form, include their notices in its documentation. The sysroot has
  them in `share/licenses/COPYING.picolibc`.
- the compiler-rt builtins: Apache-2.0 with the LLVM exception, which needs
  no notice for compiled code (`share/licenses/compiler-rt-LICENSE.TXT`).

So you may distribute your programs under any license you like, as long as
you include picolibc's notices. The examples and tests here are under the
Apache License v2.0 with LLVM Exceptions, like the rest of the SDK.

CP/M itself is not part of the SDK. `tools/qemu/cpm86-qemu.py` downloads
CP/M-86 1.1 when it runs, and ntvcm emulates the CP/M 2.2 BDOS itself.
