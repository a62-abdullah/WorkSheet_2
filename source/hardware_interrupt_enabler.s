; source/hardware_interrupt_enabler.s
; Assembly wrappers for STI (Set Interrupt Flag) and CLI (Clear Interrupt Flag)

global enable_hardware_interrupts
enable_hardware_interrupts:
    sti
    ret

global disable_hardware_interrupts
disable_hardware_interrupts:
    cli
    ret
