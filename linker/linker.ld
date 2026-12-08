ENTRY(_start)

MEMORY
{
    RAM (rwx) : ORIGIN = 0x80000000, LENGTH = 128M
}

PHDRS
{
    text PT_LOAD FLAGS(5);
    data PT_LOAD FLAGS(6);
}

SECTIONS
{
    . = ORIGIN(RAM);

    .text :
    {
        KEEP(*(.text.init))
        *(.text*)
    } > RAM :text

    .rodata :
    {
        *(.rodata*)
    } > RAM :text

    .data :
    {
        . = ALIGN(8);
        __data_start = .;
        *(.data*)
        . = ALIGN(8);
        __data_end = .;
    } > RAM :data

    __data_load_start = LOADADDR(.data);

    .bss (NOLOAD) :
    {
        . = ALIGN(8);
        __bss_start = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(8);
        __bss_end = .;
    } > RAM :data

    . = ALIGN(16);
    . += 4096;
    _stack_top = .;

    ASSERT(. <= ORIGIN(RAM) + LENGTH(RAM), "RAM overflow")
}
