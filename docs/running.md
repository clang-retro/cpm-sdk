# Running programs

[`tools/cpm86run`](../tools/cpm86run) runs `.CMD` programs on the host, with
the console and files in the current directory:

    make -C tools/cpm86run
    tools/cpm86run/cpm86run hello.cmd

[`tools/qemu/cpm86-qemu.py`](../tools/qemu/cpm86-qemu.py) runs them on the
real CP/M-86 1.1 for the IBM PC, in QEMU. It makes a boot floppy with the
programs on it, types the commands at the `A>` prompt and prints the
screen:

    tools/qemu/cpm86-qemu.py --png hello.png hello.cmd -- dir hello

It needs `qemu-system-i386`, cpmtools and clang. CP/M-86 is not part of
this SDK: the script downloads CP/M-86 1.1 from
[the Unofficial CP/M Web Site](http://www.cpm.z80.de/), which may
distribute it, and a formatted boot floppy from
[tsupplis/cpm86-kernel](https://github.com/tsupplis/cpm86-kernel).
