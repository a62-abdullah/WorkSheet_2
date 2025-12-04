 #ifndef INCLUDE_INTERRUPTS_H
 #define INCLUDE_INTERRUPTS_H
 #include "type.h"
 #define INPUT_BUFFER_SIZE256
// --- IDT Gate Types ---
#define IDT_FLAG_GATE_TASK 0x5
#define IDT_FLAG_GATE_16BIT_INT 0x6
#define IDT_FLAG_GATE_16BIT_TRAP 0x7
#define IDT_FLAG_GATE_32BIT_INT 0xE
#define IDT_FLAG_GATE_32BIT_TRAP 0xF

// --- Access Flags ---
#define IDT_FLAG_RING0 0x00 // Kernel Level
#define IDT_FLAG_RING3 0x60 // User Level
#define IDT_FLAG_PRESENT 0x80

// Segment Selector for the kernel code segment (usually 0x08)
#define KERNEL_CS 0x08
#define INTERRUPTS_DESCRIPTOR_COUNT 256
struct cpu_state {
    u32int edi;
    u32int esi;
    u32int ebp;
    // NOTE: If using PUSHA, there is a dummy 4-byte slot here for ESP, 
    // but often it's omitted in the struct definition if the assembly
    // saves registers individually. Assuming PUSHA/individual pushes saved 7 registers.
    u32int esp_dummy; 
    u32int ebx;
    u32int edx;
    u32int ecx;
    u32int eax;
} __attribute__((packed));
struct stack_state {
    u32int error_code; // Pushed by CPU or dummy push in assembly
    u32int eip;
    u32int cs;
    u32int eflags;
    u32int user_esp; // Only present if ring change occurred (not usually used here)
    u32int ss;       // Only present if ring change occurred (not usually used here)
} __attribute__((packed));
struct IDTDescriptor {
    u16int offset_low;      // bits 0..15 of the address to jump to
    u16int segment_selector; // The GDT segment selector (0x08 for kernel code)
    u8int reserved;         // Must be 0
    u8int type_and_attr;    // Flags and type of gate
    u16int offset_high;     // bits 16..31 of the address to jump to
} __attribute__((packed));
struct IDT {
    u16int size; // Size of the IDT table minus 1 (limit)
    s32int address; // Base address of the IDT table
} __attribute__((packed));

extern void idt_load(u32int idt_ptr_address);
void interrupts_install_idt();
void interrupts_init_descriptor(s32int index, u32int address);
// Initializes the IDT and loads it
void interrupt_handler(__attribute__((unused)) struct cpu_state cpu, u32int interrupt, __attribute__((unused)) struct stack_state stack);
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
extern void interrupt_handler_32();
extern void interrupt_handler_33();
extern void interrupt_handler_34();
extern void interrupt_handler_35();
extern void interrupt_handler_36();
extern void interrupt_handler_37();
extern void interrupt_handler_38();
extern void interrupt_handler_39();
extern void interrupt_handler_40();
extern void interrupt_handler_41();
extern void interrupt_handler_42();
extern void interrupt_handler_43();
extern void interrupt_handler_44();
extern void interrupt_handler_45();
extern void interrupt_handler_46();
extern void interrupt_handler_47();

#endif /* INCLUDE_INTERRUPTS */
