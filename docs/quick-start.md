# Quick start

1. Build the sysroot with [`build-sysroot.sh`](../build-sysroot.sh).
2. Compile a program for CP/M-86:

        clang --target=i8086-unknown-cpm -Os hello.c -o hello.cmd

3. Compile a program for CP/M-80 on the Z80:

        clang --target=z80-unknown-cpm -Os hello.c -o hello.com

    For the 8080 and the 8085, use `--target=i8080-unknown-cpm`.

To start a CMake project, use the
[CMake template](https://github.com/clang-retro/cmake-template):

```sh
cmake -B build -DCLANG_RETRO_TARGET=i8086-unknown-cpm
cmake --build build
```

Refer to [Start a CMake project](cmake.md).
