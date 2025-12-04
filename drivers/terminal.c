// drivers/terminal.c

#include "terminal.h"
#include "interrupts.h" // We need the buffer data, which is defined here
#include "hardware_interrupt_enabler.h" // For CLI/STI
#include "fb.h" // For error messages or if we want to print while waiting
#include "keyboard.h"
#include "io.h"
#include <stddef.h>
// NOTE: We need external access to the buffer and indices defined in interrupts.c
// Declaring them as 'extern' links them to the definitions in interrupts.c
extern  s8int input_buffer[];
extern u32int write_index;
extern u32int read_index;
static void fb_print_line(const char* str){
	fb_print(str);
	fb_newline();
}
s8int getc() {
    s8int c;
    
    while (read_index == write_index) {
	}
    // while we are manipulating them.
    disable_hardware_interrupts();
    
    // Read the character
    c = input_buffer[read_index];
    
    // Advance the read index (circularly)
    read_index = (read_index + 1) % INPUT_BUFFER_SIZE;
    
    // --- CRITICAL SECTION END ---
    enable_hardware_interrupts();
    
    return c;
}
static void cmd_help(char* args) {
    (void)args; // Ignore unused argument warning
    fb_print_line("Available commands:");
    fb_print_line("  help - Display this list.");
    fb_print_line("  version - Display OS version.");
    fb_print_line("  shutdown - Halt the system.");
}

static void cmd_version(char* args) {
    (void)args;
    fb_print_line("TinyOS 0.1 (Keyboard/Terminal support enabled)");
}

static void cmd_shutdown(char* args) {
    (void)args;
    fb_print_line("Shutting down...");
    // Halt the machine (implementation depends on your bootloader/qemu setup)
    // NOTE: This is a placeholder. A proper shutdown involves telling the 
    // motherboard or QEMU to power off (e.g., via the ACPI or specific I/O ports).
    while(1); 
}

// --- Command Table ---

static struct command command_table[] = {
    {"help", cmd_help},
    {"version", cmd_version},
    {"shutdown", cmd_shutdown},
    {NULL, NULL} // Null-terminated list
};

/**
 * @brief Parses the input and executes the command.
 * Simple implementation: Assumes the first word is the command.
 */
static void execute_command(char* input) {
    // 1. Find the end of the command name (first space or null terminator)
    int cmd_len = 0;
    while (input[cmd_len] != ' ' && input[cmd_len] != '\0') {
        cmd_len++;
    }

    // Handle empty input
    if (cmd_len == 0) {
        return;
    }
    
    // 2. Identify arguments (starts after the first space)
    char* args = (input[cmd_len] == ' ') ? &input[cmd_len + 1] : NULL;

    // 3. Temporarily null-terminate the command string for comparison
    char temp_char = input[cmd_len];
    input[cmd_len] = '\0';

    // 4. Search the command table
    for (int i = 0; command_table[i].name != NULL; i++) {
        // NOTE: You need a string comparison function (e.g., strcmp) here.
        // Assuming your 'kernel.c' or 'util.c' has a simple str_compare function:
        // if (str_compare(input, command_table[i].name) == 0) {
        
        // For simplicity, we'll implement a basic compare inline for now:
        int match = 1;
        for (int j = 0; j < cmd_len; j++) {
            if (input[j] != command_table[i].name[j] || command_table[i].name[j+1] != '\0') {
                // Not a match (or command name is longer)
                match = 0;
                break;
            }
        }
        
        if (match) {
            command_table[i].function(args);
            // Restore the input string for next use (if necessary, though we won't here)
            input[cmd_len] = temp_char; 
            return;
        }
    }

    // 5. Command not found
    fb_print("Unknown command: ");
    input[cmd_len] = temp_char; // Restore for printing
    fb_print_line(input);
}


// --- Main Terminal Loop ---

#define MAX_COMMAND_LENGTH 128

void terminal_run() {
    char command_buffer[MAX_COMMAND_LENGTH];
    u32int buffer_idx = 0;
    s8int c;
    
    // Print the welcome message and first prompt
    fb_print_line("TinyOS Console Initialized.");
    fb_print(">"); // The prompt
    
    while(1) {
        c = getc(); // Block until a character is ready
        
        if (c == '\n') { // ENTER key
            fb_newline();
            
            // Null-terminate the string
            command_buffer[buffer_idx] = '\0';
            
            // Execute the collected command
            execute_command(command_buffer);
            
            // Reset the buffer and print the next prompt
            buffer_idx = 0;
            fb_print(">");
            
        } else if (c == '\b') { // BACKSPACE key
            if (buffer_idx > 0) {
                buffer_idx--;
                fb_backspace();
            }
        } else if (buffer_idx < MAX_COMMAND_LENGTH - 1) {
            // Normal character input
            command_buffer[buffer_idx] = c;
            buffer_idx++;
            
            // Echo the character to the screen
            fb_write_char(c, 0x0F, 0x00);
        }
    }
}
