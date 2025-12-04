; source/interrupt_handlers.s

global load_idt
; load_idt Loads the interrupt descriptor table (IDT).
; stack: [esp + 4] the address of the first entry in the IDT
load_idt:
    mov eax, [esp + 4]
    lidt [eax]
    ret
