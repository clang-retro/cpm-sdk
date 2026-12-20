# Tests

    BIN=.../bin SYSROOT=.../i8086-cpm tests/run-tests.sh
    QEMU=1 BIN=.../bin SYSROOT=.../i8086-cpm tests/run-tests.sh

builds the tests in [`tests/`](../tests) in both models and checks their
output in cpm86run, and with `QEMU=1` on CP/M-86 1.1 too. `cxx26.cpp`
is the C++26 test: ranges, a coroutine generator, `std::expected`,
`std::mdspan`, `std::flat_map`, saturation arithmetic and C++26 language
features. It is compiled with `-DNO_FLOAT_FORMAT`, and in the tiny model
also with `-DNO_FORMAT` (refer to [C++ programs](cxx.md)).

`fs.cpp` tests `<filesystem>` in the small model: sizes, directory
iteration, copy, rename, `resize_file`, the read-only attribute,
`canonical` and `space`. cpm86run keeps the read-only attribute as the
write permission of the host file.
