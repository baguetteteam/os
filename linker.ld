OUTPUT_FORMAT(elf64-x86-64)
OUTPUT_ARCH(i386:x86-64)
ENTRY(kmain)

KERNEL_VMA = 0xffffffff80000000;
KERNEL_PADDR = 0x100000;

PHDRS
{
    requests PT_LOAD FLAGS(4);
    text PT_LOAD FLAGS(5);
    rodata PT_LOAD FLAGS(4);
    data PT_LOAD FLAGS(6);
}

SECTIONS
{
    . = KERNEL_VMA;

    .limine_requests_start : AT(ADDR(.limine_requests_start) - KERNEL_VMA + KERNEL_PADDR) {
        KEEP(*(.limine_requests_start))
    } :requests

    .limine_requests : AT(ADDR(.limine_requests) - KERNEL_VMA + KERNEL_PADDR) {
        KEEP(*(.limine_requests))
    } :requests

    .limine_requests_end : AT(ADDR(.limine_requests_end) - KERNEL_VMA + KERNEL_PADDR) {
        KEEP(*(.limine_requests_end))
    } :requests

    . = ALIGN(0x1000);
    .text : AT(ADDR(.text) - KERNEL_VMA + KERNEL_PADDR) {
        *(.text .text.*)
    } :text

    . = ALIGN(0x1000);
    .rodata : AT(ADDR(.rodata) - KERNEL_VMA + KERNEL_PADDR) {
        *(.rodata .rodata.*)
    } :rodata

    . = ALIGN(0x1000);
    .data : AT(ADDR(.data) - KERNEL_VMA + KERNEL_PADDR) {
        *(.data .data.*)
    } :data

    .bss : AT(ADDR(.bss) - KERNEL_VMA + KERNEL_PADDR) {
        *(COMMON)
        *(.bss .bss.*)
    } :data

    /DISCARD/ : {
        *(.eh_frame)
        *(.note .note.*)
        *(.comment)
    }
}
