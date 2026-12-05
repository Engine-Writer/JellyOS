OUTPUT_FORMAT(elf32-i386)
OUTPUT_ARCH(i386)
ENTRY(_start)

SECTIONS
{
    . = 0xF800;

    .entry16 ALIGN(16) :
    {
        __entry16_start = .;
        KEEP(*(.entry16))
        . = ALIGN(4096);
        __entry16_end = .;
    }

    .entry32 ALIGN(16) :
    {
        __entry32_start = .;
        KEEP(*(.entry32))
        . = ALIGN(4096);
        __entry32_end = .;
    }


    .text ALIGN(4096) :
    {
        __text_start = .;
        *(.text .text.*)
        . = ALIGN(4096);
        __text_end = .;
    }

    .data ALIGN(4096) :
    {
        __data_start = .;
        *(.data .data.*)
        . = ALIGN(4096);
        __data_end = .;
    }

    .rodata ALIGN(4096) :
    {
        __rodata_start = .;
        *(.rodata .rodata.*)
        . = ALIGN(4096);
        __rodata_end = .;
    }

    .bss ALIGN(4096) (NOLOAD) :
    {
        __bss_start = .;
        *(COMMON)
        *(.bss .bss.*)
        . = ALIGN(4096);
        __bss_end = .;
    }

    __image_start = 0xF800;
    __image_file_end = LOADADDR(.rodata) + SIZEOF(.rodata);
    __image_memory_end = __bss_end;

    /DISCARD/ :
    {
        *(.comment)
        *(.note*)
        *(.eh_frame*)
        *(.gcc_except_table*)
    }
}
