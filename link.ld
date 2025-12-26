ENTRY(Reset_Handler)

MEMORY {
    flash(rx)  : ORIGIN = 0x08000000, LENGTH = 1024K
    sram(rwx)  : ORIGIN = 0x20000000, LENGTH = 192K
}

_estack = ORIGIN(sram) + LENGTH(sram);

SECTIONS {
    .vectors :
    {
        . = ALIGN(4);
        KEEP(*(.vectors))
        . = ALIGN(4);
    } > flash

    .text :
    {
        . = ALIGN(4);
        *(.text*)
        . = ALIGN(4);
    } > flash

    .rodata :
    {
        . = ALIGN(4);
        *(.rodata*)
        . = ALIGN(4);
    } > flash

    /* .data runs in SRAM but is loaded from FLASH */
    .data : AT > flash
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > sram

    _sidata = LOADADDR(.data);

    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > sram

    . = ALIGN(8);
    _end = .;
}
