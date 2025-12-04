// drivers/pic.c
#include "pic.h"
#include "io.h"
#include "type.h"

// I/O Ports for the Master and Slave PICs
#define MASTER_PIC_COMMAND  0x20
#define MASTER_PIC_DATA     0x21
#define SLAVE_PIC_COMMAND   0xA0
#define SLAVE_PIC_DATA      0xA1

// Initialization Control Word definitions
#define ICW1_ICW4_NEEDED 0x01 // We need to send ICW4
#define ICW1_INIT        0x10 // Initialization command
#define ICW4_8086_MODE   0x01 // Use 8086/8088 mode

// End of Interrupt (EOI) command
#define PIC_EOI          0x20


/**
 * @brief Remaps the PIC to use interrupt vectors 0x20-0x2F.
 * * The PIC normally uses vectors 0x08-0x0F, which conflict with CPU exceptions.
 * We remap them to start at MASTER_VEC_OFFSET (0x20) and SLAVE_VEC_OFFSET (0x28).
 */
void pic_remap(u32int master_offset, u32int slave_offset) {
    u8int mask_master, mask_slave;

    // Save the current interrupt masks
    mask_master = inb(MASTER_PIC_DATA);
    mask_slave  = inb(SLAVE_PIC_DATA);

    // --- ICW1: Start initialization ---
    outb(MASTER_PIC_COMMAND, ICW1_ICW4_NEEDED | ICW1_INIT);
    // Mandatory delay between PIC I/O operations (a simple outb to port 0x80 is often enough)
    outb(0x80, 0); 

    outb(SLAVE_PIC_COMMAND, ICW1_ICW4_NEEDED | ICW1_INIT);
    outb(0x80, 0); 

    // --- ICW2: Set the vector offsets ---
    outb(MASTER_PIC_DATA, (u8int)master_offset);
    outb(0x80, 0); 

    outb(SLAVE_PIC_DATA, (u8int)slave_offset);
    outb(0x80, 0); 

    // --- ICW3: Cascade configuration ---
    // Tell Master PIC that it has a slave PIC on IRQ2 (0x04 = 1 << 2)
    outb(MASTER_PIC_DATA, 0x04);
    outb(0x80, 0); 

    // Tell Slave PIC its cascade identity (0x02)
    outb(SLAVE_PIC_DATA, 0x02);
    outb(0x80, 0); 

    // --- ICW4: Mode (8086/88 mode) ---
    outb(MASTER_PIC_DATA, ICW4_8086_MODE);
    outb(0x80, 0); 

    outb(SLAVE_PIC_DATA, ICW4_8086_MODE);
    outb(0x80, 0); 

    // Restore the masks (or disable all interrupts initially)
    outb(MASTER_PIC_DATA, mask_master);
    outb(SLAVE_PIC_DATA, mask_slave);
}


/**
 * @brief Sends an End of Interrupt (EOI) signal to the PICs after handling an interrupt.
 */
void pic_acknowledge(u32int interrupt_number) {
    // Only send EOI if the interrupt number is managed by the PICs (IRQ0-15 = Interrupts 0x20-0x2F)
    if (interrupt_number >= MASTER_VEC_OFFSET) {
        // If the interrupt came from the Slave PIC (IRQ8-15 = Interrupts 0x28-0x2F)
        if (interrupt_number >= SLAVE_VEC_OFFSET) {
            // Send EOI to the Slave PIC first
            outb(SLAVE_PIC_COMMAND, PIC_EOI);
        }
        // Always send EOI to the Master PIC
        outb(MASTER_PIC_COMMAND, PIC_EOI);
    }
}
