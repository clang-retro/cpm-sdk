# cpm-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: CP/M](https://clang-retro.github.io/assets/brand/badges/cpm.svg)](https://github.com/clang-retro/cpm-sdk)

The CP/M SDK lets you make CP/M programs with clang from
[clang-retro/llvm](https://github.com/clang-retro/llvm). It supports
these systems:

- CP/M-86 (CP/M-86 1.1, CP/M-86 Plus and Concurrent CP/M), with
  `--target=i8086-unknown-cpm`.
- CP/M-80 (CP/M 2.2, CP/M 3 and compatible systems) on the Z80, with
  `--target=z80-unknown-cpm`, and on the 8080 and 8085, with
  `--target=i8080-unknown-cpm`.

The SDK has a C library, emulators for tests, and examples.

Completeness: 100% ([how we measure](docs/completeness.md))

## Quick start

Build the sysroot with [`build-sysroot.sh`](build-sysroot.sh). Then
compile a program:

    clang --target=i8086-unknown-cpm -Os hello.c -o hello.cmd
    clang --target=z80-unknown-cpm -Os hello.c -o hello.com

To start a CMake project, use the [CMake template](https://github.com/clang-retro/cmake-template):

```sh
cmake -B build -DCLANG_RETRO_TARGET=i8086-unknown-cpm
cmake --build build
```

Refer to [Start a CMake project](docs/cmake.md).

## Documentation

Refer to [docs/index.md](docs/index.md).

## License

The SDK is under the Apache License v2.0 with LLVM Exceptions, the
license of the LLVM Project.
You can use your own license for the programs that you build, but you
must include the picolibc notices. Refer to [LICENSE](LICENSE) and
[docs/license.md](docs/license.md).
