# BaguetteOS

BaguetteOS is an experimental x86-64 operating system project.

The repository contains the operating-system source: boot protocol integration, the freestanding kernel, and the system architecture. The official website lives in [baguetteteam/client](https://github.com/baguetteteam/client).

## Current state

The initial kernel bootstrap targets Limine and requests a 32-bit RGB framebuffer. When booted, it clears the display, draws a small BaguetteOS wordmark, and halts.

This is an early kernel foundation, not a complete operating system. Memory management, interrupts, scheduling, storage, drivers, and the JavaScript system runtime are not implemented yet.

## Build

Requirements:

- An `x86_64-elf` GCC toolchain
- GNU Make
- An ELF-capable binutils toolchain

Build the kernel ELF:

```sh
make
```

Inspect the resulting ELF:

```sh
make check
```

Clean generated files:

```sh
make clean
```

The kernel output is `build/kernel.elf`. ISO packaging and QEMU boot automation are not included yet.

## Repository layout

- `kernel/` — freestanding kernel entry point
- `include/` — boot protocol declarations
- `docs/` — architecture notes
- `linker.ld` — x86-64 kernel memory layout
- `Makefile` — kernel build

## Development principle

Keep the boot path small and understandable. Add hardware and operating-system facilities incrementally, and document what is implemented separately from what is planned.
