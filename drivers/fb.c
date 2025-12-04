// drivers/fb.c
#include "fb.h"

// Memory-Mapped I/O address for VGA Text Buffer (Video RAM)
#define FB_ADDRESS 0x000B8000
// I/O Ports for the VGA Controller (CRT Controller registers)
#define FB_COMMAND_PORT 0x3D4 // Command port: tells the controller *what* register to set
#define FB_DATA_PORT 0x3D5    // Data port: sends the actual data

/**
 * Helper function to write a byte to an I/O port using inline assembly.
 * We use the 'outb' instruction.
 * %0 is the data (a), %1 is the port (Nd - constant/variable port number).
 */
static void outb(unsigned short port, unsigned char data) {
    __asm__ volatile ("outb %0, %1" : : "a"(data), "Nd"(port));
}

/**
 * Writes a character and color attributes to a specific cell index (i) 
 * in the VGA text buffer (Memory-Mapped I/O).
 * Each cell is 2 bytes: [ASCII char] [Color byte]
 */
void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg) {
    // The framebuffer is treated as an array of bytes
    unsigned char* fb = (unsigned char*) FB_ADDRESS;
    
    // Character byte is at index i * 2
    fb[i * 2] = c;
    
    // Color byte is at index i * 2 + 1. It combines foreground (bits 0-3) and background (bits 4-7).
    fb[i * 2 + 1] = (bg << 4) | (fg & 0x0F);
}

/**
 * Clears the entire framebuffer by writing a space character (32) with a blank color 
 * to every cell.
 */
void fb_clear() {
    for (unsigned int i = 0; i < FB_ROWS * FB_COLS; i++) {
        // Light Grey foreground (15), Black background (0)
        fb_write_cell(i, ' ', 15, 0); 
    }
    // Reset cursor to top-left (0, 0)
    fb_move_cursor(0, 0);
}

/**
 * Moves the hardware cursor to the given (x, y) coordinates using I/O ports.
 */
void fb_move_cursor(unsigned short x, unsigned short y) {
    // Calculate the 1D position from 2D coordinates
    unsigned short pos = y * FB_COLS + x;

    // Send the high byte of the position
    // Register 14 (0x0E) is the High Cursor Position Register
    outb(FB_COMMAND_PORT, 14); 
    outb(FB_DATA_PORT, (pos >> 8) & 0x00FF);

    // Send the low byte of the position
    // Register 15 (0x0F) is the Low Cursor Position Register
    outb(FB_COMMAND_PORT, 15);
    outb(FB_DATA_PORT, pos & 0x00FF);
}

/**
 * Prints a null-terminated string to the framebuffer.
 * NOTE: This is a simplified version that assumes starting at (0,0) and doesn't handle 
 * scrolling or complex line breaks yet, but fulfills the printing requirement.
 */
void fb_write_str(const char* buf, unsigned char fg, unsigned char bg) {
    // Start at position 0 (top-left) for simplicity
    unsigned int current_pos = 0; 

    for (int i = 0; buf[i] != '\0'; i++) {
        char c = buf[i];
        
        if (c == '\n') {
            // Handle newline: move to the start of the next row
            current_pos = ((current_pos / FB_COLS) + 1) * FB_COLS;
        } else {
            // Write the character
            fb_write_cell(current_pos, c, fg, bg);
            current_pos++;
        }
        
        // Update the cursor position
        unsigned short x = current_pos % FB_COLS;
        unsigned short y = current_pos / FB_COLS;
        fb_move_cursor(x, y);
    }
}
