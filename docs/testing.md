# Tests

    BIN=.../bin SYSROOT=.../i8086-cpm tests/run-tests.sh
    QEMU=1 BIN=.../bin SYSROOT=.../i8086-cpm tests/run-tests.sh

builds the tests in [`tests/`](../tests) in both models and checks their
output in cpm86run, and with `QEMU=1` on CP/M-86 1.1 too.
