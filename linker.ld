ENTRY(hal_entry)

PHDRS
{
    text PT_LOAD FLAGS(5); /* R + X */
    data PT_LOAD FLAGS(6); /* R + W */
    note PT_NOTE FLAGS(4); /* R */
}

SECTIONS
{
    . = 0x00100000;

    .text : ALIGN(4K) {
        *(.text*)
        *(.rodata*)
    } :text

    .note.pvh : ALIGN(4) {
        KEEP(*(.note.pvh))
    } :text :note

    .data : ALIGN(4K) {
        *(.data*)
    } :data

    .bss : ALIGN(4K) {
        *(COMMON)
        *(.bss*)
    } :data
}
