OUTPUT_FORMAT(elf32-i386)
OUTPUT_ARCH(i386)
ENTRY(_start)

SECTIONS
{
    . = 0xF800;

    .entry16 ALIGN(16) :
    {
        Q_entry16_start = .;
        KEEP(*(.entry16))
    }

    .entry32 ALIGN(16) :
    {
        Q_entry32_start = .;
        KEEP(*(.entry32))
    }


    .text ALIGN(4096) :
    {
        Q_text_start = .;
        *(.text .text.*)
    }

    .data ALIGN(4096) :
    {
        Q_data_start = .;
        *(.data .data.*)
    }

    .rodata ALIGN(4096) :
    {
        Q_rodata_start = .;
        *(.rodata .rodata.*)
    }

    
    .drivers : SUBALIGN(1) {
        __drivers_start = .;
        KEEP(*(.drivers))
        __drivers_end = .;
    } :data

    .bss ALIGN(4096) (NOLOAD) :
    {
        Q_bss_start = .;
        *(COMMON)
        *(.bss .bss.*)
    }

    Q_image_start = 0xF800;
    Q_image_file_end = LOADADDR(.rodata) + SIZEOF(.rodata);
    Q_image_memory_end = .;

    /DISCARD/ :
    {
        *(.comment)
        *(.note*)
        *(.eh_frame*)
        *(.gcc_except_table*)
    }
}
