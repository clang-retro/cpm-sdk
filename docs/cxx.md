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
- Strings and streams, on the C library.
- `<filesystem>` in the small model. Refer to [Files](#files).

## Limits

- Exceptions and RTTI are off by default. `-fexceptions` links the
  libraries in `lib/<model>/eh/`, with the setjmp-based unwinder.
- There are no threads.
- The code of a program must fit in 64 KiB (small) or the code and data
  together in 64 KiB (tiny).
- `std::format` and `std::print` work in the small model for integers,
  strings, characters, `bool`, pointers and ranges. A floating-point
  argument links the floating-point formatters, about 45 KiB of code.
  Thus it does not fit. Use `snprintf` or `std::to_chars` to format
  floating-point numbers. In the tiny model `std::format` does not fit.
- In the tiny and small models, a floating-point argument of
  `std::format` is a `handle`, as an argument of a user type is. Thus
  `basic_format_arg::visit` gives a `handle` for it, not a `double`.
- The terminate message does not demangle names.
- The console can not seek. Thus `std::cin.sync()` can not give back
  the characters that the stream has read and not used.

## Files

CP/M has no directories. A drive is the only directory: `"B:"`, `"B:/"`,
`"."` and `""` are directories, and `directory_iterator` gives the files of
the current user number on the drive. `create_directory` fails.

- The size of a binary file is a number of 128-byte records. The size of a
  text file stops at the first Ctrl-Z.
- `permissions` sets or clears the read-only attribute. A mode with a
  write bit clears it.
- `resize_file` uses BDOS function 99 on CP/M-86 Plus. On CP/M-86 1.1 it
  copies the file to a shorter file, which needs free space for the copy.
- `last_write_time` can not set a time: CP/M has no call for it.
- `canonical` gives `B:NAME.TYP`. `space` reads the disk parameter
  block.
- `<filesystem>` needs about 62 KiB of code. Thus it does not fit in the
  tiny model.
