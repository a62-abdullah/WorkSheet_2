; source/io.s
; This file contains assembly wrappers for I/O port access.
section .text
	global inb
	global outb
	global disable_hardware_interrupts
        global enable_hardware_interrupts
; inb returns a byte from the given I/O port
; stack: [esp + 4] The address of the I/O port
inb:
    mov dx, [esp + 4]    ; move the address of the I/O port to the dx register
    in al, dx            ; read a byte from the I/O port and store it in the al register
    ret                  ; return the read byte (in al)

outb:
   mov dx, [esp+4]
   mov al, [esp+8]
   out dx, al
   ret

disable_hardware_interrupts:
    cli
    ret

enable_hardware_interrupts:
    sti
    ret
