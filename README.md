# cpm-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: CP/M](https://clang-retro.github.io/assets/brand/badges/cpm.svg)](https://github.com/clang-retro/cpm-sdk)

The CP/M SDK lets you make CP/M programs with clang from
[clang-retro/llvm](https://github.com/clang-retro/llvm). It supports
CP/M-86 on the 8086, and CP/M-80 on the Z80, 8080 and 8085. The SDK has
a C library, the C++ library, emulators for tests, and examples.

Completeness: 100% ([how we measure it](docs/completeness.md))

## Get started

- [Quick start](docs/quick-start.md)
- [Start a CMake project](docs/cmake.md).

## Documentation

- [All documentation](docs/index.md)
- [CP/M-80](docs/cpm80.md)
- [Running programs](docs/running.md)

## License

The SDK is under the Apache License v2.0 with LLVM Exceptions, the
license of the LLVM Project. You can use your own license for the programs that you build,
but you must include the picolibc notices. Refer to [LICENSE](LICENSE)
and [docs/license.md](docs/license.md).
