# C++ programs

    clang++ --target=i8086-unknown-cpm -std=c++2c -Os prog.cpp -o prog.cmd

`build-sysroot.sh` builds libc++ and libc++abi from LLVM for the tiny and
small models. It uses the libc++ script of
[dos-sdk](https://github.com/clang-retro/dos-sdk) (`DOS_SDK=`, default
`../dos-sdk`). `NO_CXX=1` skips it.

## What you get

- The C++26 library of libc++: containers, algorithms, ranges and views
  (`std::views::zip`, `enumerate`, `concat`, `stride`, `chunk_by`,
  `std::ranges::to`), `std::expected`, `std::mdspan`, `std::flat_map`,
  `std::span::at`, saturation arithmetic (`std::saturating_add`) and
  `<coroutine>`.
- The C++26 language: pack indexing, `= delete("reason")`, the `_`
  placeholder and the rest that clang has.
- Strings, streams and `<filesystem>`, on the C library.

## Limits

- Exceptions and RTTI are off by default. `-fexceptions` links the
  libraries in `lib/<model>/eh/`, with the setjmp-based unwinder.
- There are no threads.
- The code of a program must fit in 64 KiB (small) or the code and data
  together in 64 KiB (tiny). `std::format` and `std::print` need about
  95 KiB of code on the 8086, because they include the formatters of all
  argument types. Thus they do not fit. Use `snprintf` or
  `std::to_chars` to format numbers.
- The terminate message does not demangle names.
