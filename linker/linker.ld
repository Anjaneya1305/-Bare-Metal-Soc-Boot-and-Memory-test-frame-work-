ENTRY(_start)

MEMORY
{
    RAM (rwx) : ORIGIN = 0x80000000, LENGTH = 128M
}

SECTIONS
{
    . = ORIGIN(RAM);

    .text :
    {
        KEEP(*(.text.init))
        *(.text*)
    } > RAM

    .rodata :
    {
        *(.rodata*)
    } > RAM

    /* Initialized data section */
    .data :
    {
        . = ALIGN(8);
        __data_start = .;
        *(.data*)
        . = ALIGN(8);
        __data_end = .;
    } > RAM

    __data_load_start = LOADADDR(.data);

    /* Zero-initialized data section */
    .bss (NOLOAD) :
    {
        . = ALIGN(8);
        __bss_start = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(8);
        __bss_end = .;
    } > RAM

    /* Reserve stack memory */
    . = ALIGN(16);
    . += 4096;
    _stack_top = .;

    /* Detect RAM overflow */
    ASSERT(. <= ORIGIN(RAM) + LENGTH(RAM), "RAM overflow")
}
