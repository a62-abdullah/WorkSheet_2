// drivers/fb.c
#include "fb.h"
#include "type.h"

// Memory-Mapped I/O address for VGA Text Buffer (Video RAM)
#define FB_ADDRESS 0x000B8000
// I/O Ports for the VGA Controller (CRT Controller registers)
#define FB_COMMAND_PORT 0x3D4 // Command port: tells the controller *what* register to set
#define FB_DATA_PORT 0x3D5    // Data port: sends the actual data
static u16int cursor_x=0;
static u16int cursor_y=0;
unsigned char current_fg = 0x0F;
unsigned char current_bg = 0x00;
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
void fb_print(const char *str) {
    if (str == 0) {
        return;
    }

    // Iterate until the null-terminator is found
    while (*str != '\0') {
        fb_write_char(*str, current_fg, current_bg);
        str++;
    }
}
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
    cursor_x=x;
    cursor_y=y;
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
	for (int i = 0; buf[i] != '\0'; i++) {
        // Use the new single-character function for all logic
        fb_write_char(buf[i], fg, bg);
    }
 }
// drivers/fb.c

void fb_newline() {
    // Reset X position to the left edge
    cursor_x = 0;
    
    // Increment Y position (move to the next row)
    cursor_y++;
    
    // **Simple Scrolling Logic:** If we reach the last row, reset Y to 0
    // (A real OS would shift all rows up, but a reset is simpler for now)
    if (cursor_y >= FB_ROWS) {
        cursor_y = 0;
        fb_clear(); // Clears the screen before starting over
    }
    
    // Move the hardware cursor
    fb_move_cursor(cursor_x, cursor_y);
}// drivers/fb.c

void fb_backspace() {
    // Cannot backspace past the top-left corner
    if (cursor_x == 0 && cursor_y == 0) {
        return;
    }
    
    // Move cursor back one column
    if (cursor_x > 0) {
        cursor_x--;
    } 
    // If we're at the beginning of a line, wrap up to the end of the previous line
    else if (cursor_y > 0) {
        cursor_y--;
        cursor_x = FB_COLS - 1; // Move to the last column of the previous row
    }

    // Move the hardware cursor to the new position
    fb_move_cursor(cursor_x, cursor_y);
    
    // Overwrite the character at this position with a blank space
    unsigned int i = cursor_y * FB_COLS + cursor_x;
    fb_write_cell(i, ' ', LIGHT_GREY, BLACK); // Assuming LIGHT_GREY/BLACK are defined
}
// drivers/fb.c

void fb_write_char(char c, unsigned char fg, unsigned char bg) {
    if (c == '\n') {
        // If it's a newline, handle it with the dedicated function
        fb_newline();
        return;
    }
    
    // Check if we need to wrap to the next line before printing
    if (cursor_x >= FB_COLS) {
        fb_newline(); 
    }
    
    // Calculate 1D index and write the cell
    unsigned int i = cursor_y * FB_COLS + cursor_x;
    fb_write_cell(i, c, fg, bg);
    
    // Move the cursor one position right
    cursor_x++;
    fb_move_cursor(cursor_x, cursor_y);
}
