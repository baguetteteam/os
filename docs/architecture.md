# BaguetteOS architecture

## Current target

- Architecture: x86-64
- Firmware: UEFI first; BIOS compatibility through Limine
- Boot protocol: Limine
- Kernel language: freestanding C
- First execution target: QEMU
- Initial hardware output: Limine framebuffer

## Boot flow

1. Firmware starts the Limine bootloader.
2. Limine loads the ELF kernel and provides boot protocol responses.
3. The kernel validates the base revision and framebuffer response.
4. The kernel initializes a basic framebuffer display.
5. The kernel halts after displaying its first boot screen.

## Planned layers

The project is intentionally starting with a small, inspectable kernel. The following systems are not implemented yet:

- Physical and virtual memory management
- Interrupt descriptor table and exception handling
- Scheduler and task model
- Device discovery and drivers
- Storage and filesystem
- JavaScript runtime and system services
- User interface and application model

These components should be added incrementally, with the boot path and hardware assumptions documented as they become real.
