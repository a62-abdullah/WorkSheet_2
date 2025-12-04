/* source/link.ld (written for GNU LD) */
ENTRY (loader) /* the name of the entry label [cite: 79, 80] */

SECTIONS {
    . = 0x00100000; /* the code should be loaded at 1 MB + [cite: 82, 83] */

    .text ALIGN(0x1000) : /* align at 4 KB [cite: 84, 85] */
    {
        *(.text) /* all text sections from all files [cite: 87, 88] */
    }

    .rodata ALIGN(0x1000) : /* align at 4 KB [cite: 90] */
    {
        *(.rodata*) /* all read-only data sections from all files [cite: 92, 93] */
    }

    .data ALIGN(0x1000) : /* align at 4 KB [cite: 95, 96] */
    {
        *(.data) /* all data sections from all files [cite: 98, 99] */
    }

    .bss ALIGN(0x1000) : /* align at 4 KB [cite: 101, 105] */
    {
        *(COMMON) /* all COMMON sections from all files [cite: 103, 106] */
        *(.bss) /* all bss sections from all files [cite: 104, 107] */
    }
}
