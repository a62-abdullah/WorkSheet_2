; source/loader.asm
; Minimal kernel that adheres to the Multiboot Specification

global loader                 ; the entry symbol for ELF [cite: 46]
section .text:

    ; Multiboot header [cite: 71]
    MAGIC_NUMBER equ 0x1BADB002 ; define the magic number constant [cite: 47, 53]
    FLAGS        equ 0x0        ; multiboot flags [cite: 49, 54]
    CHECKSUM     equ -(MAGIC_NUMBER + FLAGS) ; calculate the checksum [cite: 51, 52, 55]
                                             ; (magic number + checksum + flags should equal 0) [cite: 56]
    
    align 4
    dd MAGIC_NUMBER             ; write the magic number to the machine [cite: 60]
    dd FLAGS                    ; the flags [cite: 60]
    dd CHECKSUM                 ; and the checksum [cite: 60]
    extern kernel_main

loader: ; the loader label (defined as entry point in linker script) [cite: 60, 79]
    mov esp, 0x000FF000
    mov eax, 0xCAFEBABE ; place the number 0xCAFEBABE in the register eax [cite: 60, 61]
    call kernel_main
.loop:
     cli
     hlt
    
