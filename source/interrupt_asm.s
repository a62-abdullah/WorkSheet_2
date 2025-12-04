;Source/interrupt_asm.s;

extern interrupt_handler
%macro no_error_code_interrupt_handler 1
global interrupt_handler_%1
interrupt_handler_%1:
 	push dword 0 ;   push 0as errorcode
 	push dword %1 ;push theinterrupt number
 	jmp common_interrupt_handler ; jumpto thecommon handler
%endmacro

%macro error_code_interrupt_handler 1
global interrupt_handler_%1
interrupt_handler_%1:
	 push dword %1 ;push theinterrupt number
 	 jmp common_interrupt_handler ;	jump tothe commonhandler
%endmacro

common_interrupt_handler:
	 ; save the registers
	 push eax
	 push ebx
	 push ecx
	 push edx
	 push ebp
	 push esi
	 push edi
	
	 push esp
	 ;call the C function : void interrupt_handler(cpu_state, u32int interrupt, stack_state)
	 call  interrupt_handler
	 add esp, 4
         ;restore the registers
  	 pop edi
  	 pop esi
  	 pop ebp
  	 pop edx
  	 pop ecx
  	 pop ebx
  	 pop eax
  	 ; restorethe esp
  	 add esp,8
  	 ; returnto thecode that gotinterrupted
  	 iret

; Exceptions 0-7 (All except 8 have no error code)
no_error_code_interrupt_handler 0
no_error_code_interrupt_handler 1
no_error_code_interrupt_handler 2
no_error_code_interrupt_handler 3
no_error_code_interrupt_handler 4
no_error_code_interrupt_handler 5
no_error_code_interrupt_handler 6
no_error_code_interrupt_handler 7
; Exception 8 (Double Fault - has error code)
error_code_interrupt_handler 8

; Exceptions 9-17 (All except 10, 11, 12, 13, 17 have no error code)
no_error_code_interrupt_handler 9
error_code_interrupt_handler 10
error_code_interrupt_handler 11
error_code_interrupt_handler 12
error_code_interrupt_handler 13
no_error_code_interrupt_handler 14
no_error_code_interrupt_handler 15
no_error_code_interrupt_handler 16
error_code_interrupt_handler 17

; Exceptions 18-31 (All have no error code)
no_error_code_interrupt_handler 18
no_error_code_interrupt_handler 19
no_error_code_interrupt_handler 20
no_error_code_interrupt_handler 21
no_error_code_interrupt_handler 22
no_error_code_interrupt_handler 23
no_error_code_interrupt_handler 24
no_error_code_interrupt_handler 25
no_error_code_interrupt_handler 26
no_error_code_interrupt_handler 27
no_error_code_interrupt_handler 28
no_error_code_interrupt_handler 29
no_error_code_interrupt_handler 30
no_error_code_interrupt_handler 31

; --- Define Stubs for IRQs (32-47) ---

; IRQ 0-15 (Interrupts 32-47, all have no error code)
no_error_code_interrupt_handler 32  ; IRQ 0: Timer
no_error_code_interrupt_handler 33  ; IRQ 1: Keyboard
no_error_code_interrupt_handler 34  ; IRQ 2: Cascade
no_error_code_interrupt_handler 35  ; IRQ 3: COM2
no_error_code_interrupt_handler 36  ; IRQ 4: COM1
no_error_code_interrupt_handler 37  ; IRQ 5: LPT2
no_error_code_interrupt_handler 38  ; IRQ 6: Floppy
no_error_code_interrupt_handler 39  ; IRQ 7: LPT1
no_error_code_interrupt_handler 40  ; IRQ 8: RTC
no_error_code_interrupt_handler 41  ; IRQ 9: Free
no_error_code_interrupt_handler 42  ; IRQ 10: Free
no_error_code_interrupt_handler 43  ; IRQ 11: Free
no_error_code_interrupt_handler 44  ; IRQ 12: Mouse
no_error_code_interrupt_handler 45  ; IRQ 13: FPU
no_error_code_interrupt_handler 46  ; IRQ 14: Primary ATA
no_error_code_interrupt_handler 47  ; IRQ 15: Secondary ATA
