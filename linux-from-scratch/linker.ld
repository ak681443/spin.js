/* Linker script for Linux From Scratch kernel */

ENTRY(_start)

SECTIONS
{
    . = 0x1000;     /* Must match KERNEL_OFFSET in boot.asm */

    .text : {
        *(.text)
    }

    .rodata : {
        *(.rodata)
    }

    .data : {
        *(.data)
    }

    .bss : {
        *(COMMON)
        *(.bss)
    }
}
