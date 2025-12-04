#include "interrupts.h"
#include "pic.h"
#include "io.h"
#include "fb.h"
#include "keyboard.h"
#include "type.h"

// --- Constants and Global Variables ---

#define INTERRUPTS_DESCRIPTOR_COUNT 256
#define INTERRUPTS_KEYBOARD 33
#define KERNEL_CS 0x08 // Kernel Code Segment Selector

// IDT structures
struct IDTDescriptor idt_descriptors[INTERRUPTS_DESCRIPTOR_COUNT];
struct IDT idt;
u32int BUFFER_COUNT; // Global variable used in your snippet

// Keyboard input buffer
// NOTE: Deleted the redundant u8int input_buffer[INPUT_BUFFER_SIZE]; declaration
s8int input_buffer[INPUT_BUFFER_SIZE];
u32int write_index = 0;
u32int read_index = 0;
u8int buffer_index = 0;


// --- Assembly Stub Declarations (All 48 stubs) ---

// Declared external assembly stubs for interrupts 0 through 47
extern void interrupt_handler_0();
extern void interrupt_handler_1();
extern void interrupt_handler_2();
extern void interrupt_handler_3();
extern void interrupt_handler_4();
extern void interrupt_handler_5();
extern void interrupt_handler_6();
extern void interrupt_handler_7();
extern void interrupt_handler_8();
extern void interrupt_handler_9();
extern void interrupt_handler_10();
extern void interrupt_handler_11();
extern void interrupt_handler_12();
extern void interrupt_handler_13();
extern void interrupt_handler_14();
extern void interrupt_handler_15();
extern void interrupt_handler_16();
extern void interrupt_handler_17();
extern void interrupt_handler_18();
extern void interrupt_handler_19();
extern void interrupt_handler_20();
extern void interrupt_handler_21();
extern void interrupt_handler_22();
extern void interrupt_handler_23();
extern void interrupt_handler_24();
extern void interrupt_handler_25();
extern void interrupt_handler_26();
extern void interrupt_handler_27();
extern void interrupt_handler_28();
extern void interrupt_handler_29();
extern void interrupt_handler_30();
extern void interrupt_handler_31();
extern void interrupt_handler_32(); // IRQ0 - Timer
extern void interrupt_handler_33(); // IRQ1 - Keyboard
extern void interrupt_handler_34(); // IRQ2 - Cascade
extern void interrupt_handler_35(); // IRQ3 - COM2
extern void interrupt_handler_36(); // IRQ4 - COM1
extern void interrupt_handler_37(); // IRQ5 - LPT2
extern void interrupt_handler_38(); // IRQ6 - Floppy
extern void interrupt_handler_39(); // IRQ7 - LPT1
extern void interrupt_handler_40(); // IRQ8 - RTC
extern void interrupt_handler_41(); // IRQ9
extern void interrupt_handler_42(); // IRQ10
extern void interrupt_handler_43(); // IRQ11
extern void interrupt_handler_44(); // IRQ12 - Mouse
extern void interrupt_handler_45(); // IRQ13 - FPU
extern void interrupt_handler_46(); // IRQ14 - Primary ATA
extern void interrupt_handler_47(); // IRQ15 - Secondary ATA


// --- IDT Setup Functions ---

/**
 * @brief Sets a single entry in the IDT.
 */
void interrupts_init_descriptor(s32int index, u32int address) {
    // Offset bits 0..15
    idt_descriptors[index].offset_low = (address & 0xFFFF);
    
    // Offset bits 16..31
    idt_descriptors[index].offset_high = (address >> 16) & 0xFFFF;
    
    // Segment selector: 0x08 for the Kernel Code Segment in the GDT
    idt_descriptors[index].segment_selector = KERNEL_CS;
    
    // Must be 0
    idt_descriptors[index].reserved = 0x00;
    
    // Flags: P=1, DPL=0, S=0 (System), Type=1110 (32-bit Interrupt Gate)
    // 0x01 << 7 is the Present flag (P)
    // 0xe is the 32-bit Interrupt Gate type (1110)
    idt_descriptors[index].type_and_attr = (0x01 << 7) | (0x00 << 6) | (0x00 << 5) | 0xe;
}

/**
 * @brief Initializes the IDT with all 48 handlers and loads it.
 */
void interrupts_install_idt() {
    // 1. Set the IDT address and size
    idt.address = (s32int) &idt_descriptors;
    idt.size = sizeof(struct IDTDescriptor) * INTERRUPTS_DESCRIPTOR_COUNT - 1; // Size is limit, so -1

    // 2. Set all 48 interrupt gates (Required to prevent Triple Faults)
    
    // Exceptions 0-31
    interrupts_init_descriptor(0, (u32int) interrupt_handler_0);
    interrupts_init_descriptor(1, (u32int) interrupt_handler_1);
    interrupts_init_descriptor(2, (u32int) interrupt_handler_2);
    interrupts_init_descriptor(3, (u32int) interrupt_handler_3);
    interrupts_init_descriptor(4, (u32int) interrupt_handler_4);
    interrupts_init_descriptor(5, (u32int) interrupt_handler_5);
    interrupts_init_descriptor(6, (u32int) interrupt_handler_6);
    interrupts_init_descriptor(7, (u32int) interrupt_handler_7);
    interrupts_init_descriptor(8, (u32int) interrupt_handler_8);
    interrupts_init_descriptor(9, (u32int) interrupt_handler_9);
    interrupts_init_descriptor(10, (u32int) interrupt_handler_10);
    interrupts_init_descriptor(11, (u32int) interrupt_handler_11);
    interrupts_init_descriptor(12, (u32int) interrupt_handler_12);
    interrupts_init_descriptor(13, (u32int) interrupt_handler_13);
    interrupts_init_descriptor(14, (u32int) interrupt_handler_14);
    interrupts_init_descriptor(15, (u32int) interrupt_handler_15);
    interrupts_init_descriptor(16, (u32int) interrupt_handler_16);
    interrupts_init_descriptor(17, (u32int) interrupt_handler_17);
    interrupts_init_descriptor(18, (u32int) interrupt_handler_18);
    interrupts_init_descriptor(19, (u32int) interrupt_handler_19);
    interrupts_init_descriptor(20, (u32int) interrupt_handler_20);
    interrupts_init_descriptor(21, (u32int) interrupt_handler_21);
    interrupts_init_descriptor(22, (u32int) interrupt_handler_22);
    interrupts_init_descriptor(23, (u32int) interrupt_handler_23);
    interrupts_init_descriptor(24, (u32int) interrupt_handler_24);
    interrupts_init_descriptor(25, (u32int) interrupt_handler_25);
    interrupts_init_descriptor(26, (u32int) interrupt_handler_26);
    interrupts_init_descriptor(27, (u32int) interrupt_handler_27);
    interrupts_init_descriptor(28, (u32int) interrupt_handler_28);
    interrupts_init_descriptor(29, (u32int) interrupt_handler_29);
    interrupts_init_descriptor(30, (u32int) interrupt_handler_30);
    interrupts_init_descriptor(31, (u32int) interrupt_handler_31);

    // IRQs 0-15 (Interrupts 32-47)
    interrupts_init_descriptor(32, (u32int) interrupt_handler_32);
    interrupts_init_descriptor(33, (u32int) interrupt_handler_33); // Keyboard
    interrupts_init_descriptor(34, (u32int) interrupt_handler_34);
    interrupts_init_descriptor(35, (u32int) interrupt_handler_35);
    interrupts_init_descriptor(36, (u32int) interrupt_handler_36);
    interrupts_init_descriptor(37, (u32int) interrupt_handler_37);
    interrupts_init_descriptor(38, (u32int) interrupt_handler_38);
    interrupts_init_descriptor(39, (u32int) interrupt_handler_39);
    interrupts_init_descriptor(40, (u32int) interrupt_handler_40);
    interrupts_init_descriptor(41, (u32int) interrupt_handler_41);
    interrupts_init_descriptor(42, (u32int) interrupt_handler_42);
    interrupts_init_descriptor(43, (u32int) interrupt_handler_43);
    interrupts_init_descriptor(44, (u32int) interrupt_handler_44);
    interrupts_init_descriptor(45, (u32int) interrupt_handler_45);
    interrupts_init_descriptor(46, (u32int) interrupt_handler_46);
    interrupts_init_descriptor(47, (u32int) interrupt_handler_47);


    // 3. Load the IDT using the assembly function
    // NOTE: This assumes extern void load_idt(s32int idt_ptr_address); is in interrupts.h
//    load_idt((s32int) &idt);

    // 4. Remap the PIC
    // NOTE: Assumes PIC_1_OFFSET (0x20) and PIC_2_OFFSET (0x28) are defined in pic.h
    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);

    // 5. Unmask keyboard interrupt (IRQ1, which is bit 1 of the Master PIC mask, 0x21)
    // Reads the current mask, clears bit 1, and writes it back.
    outb(0x21, inb(0x21) & ~(1 << 1));
}


// --- Main C Interrupt Handler ---

/**
 * @brief The main C interrupt handler called from assembly.
 */
void interrupt_handler(__attribute__((unused)) struct cpu_state cpu, u32int interrupt, __attribute__((unused)) struct stack_state stack) {
    u8int input;
    u8int ascii;
    
    switch (interrupt) {
        case INTERRUPTS_KEYBOARD:
            // Check if keyboard buffer (0x64) is ready for reading (bit 0 is set)
            while ((inb (0x64) & 1)) {
                input = keyboard_read_scan_code();
                
                // Check for key release (most significant bit is 1 for release)
                if (!(input & 0x80)) { 
                    
                    // Check if the scan code is valid for ASCII conversion
                    if (input <= 83) {
                        ascii = keyboard_scan_code_to_ascii(input);
                        
                        if (ascii != 0) {
                            if (ascii == '\b') {
                                fb_backspace();
                            }
                            else if (ascii == '\n') {
                                fb_newline();
                                // Logic for handling command execution here
                            }
                            else {
                                // Add character to the input buffer
                                input_buffer[write_index] = ascii;	
                                write_index = (write_index + 1) % INPUT_BUFFER_SIZE ;
                                
                                // Echo character to the screen
                                fb_write_char(ascii, 0x0F,0x00);
                            }
                        }
                    }
                }
            }
            break;
            
        // Default case for other exceptions/interrupts can be added here
        default:
            // Optionally print a message for unhandled interrupts
            break;
    }

    // Acknowledge the PIC if the interrupt was a hardware interrupt (IRQ 0-15 = Int 32-47)
    // NOTE: Assumes pic_acknowledge() is declared in pic.h and handles both PICs.
    if (interrupt >= PIC_1_OFFSET && interrupt < PIC_1_OFFSET + 16) {
        pic_acknowledge(interrupt);
    }
}
