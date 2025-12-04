# Worksheet 2 Part 1: Tiny OS Development
  This repository provides the solution for Worksheet 2, Part 1, focusing on building a small, bootable operating system kernel using Assembly and C, and implementing a Framebuffer I/O driver1.
  The project was developed in a Windows Subsystem for Linux (WSL) environment using Ubuntu, leveraging essential tools like nasm, gcc, ld, and qemu-system-i3862.
  The build process utilizes the modern grub-mkrescue command to create the bootable ISO, resolving the dependency on the deprecated stage2_eltorito file3333.
  ## Task 1: Building the Smallest OS
  The goal was to create a minimal, multiboot-compliant kernel that runs in 32-bit protected mode and demonstrates functionality by writing a specific magic number to a CPU register4.Implementation DetailsAssembly Kernel (loader.asm): 
  The kernel was implemented in Assembly to define the Multiboot Header and load the required value5.
  #### Multiboot Header:
  Essential for GRUB, it defines the magic number 0x1BADB002 and a checksum to ensure integrity.
  **Kernel Action:** 
  Upon boot,the loader entry point executes
  ```assembly
  mov eax, 0xCAFEBABE,
 ```
placing the hexadecimal value $0\times\text{CAFEBABE}$ into the EAX register.
***Linking (source/link.ld):*** 
A custom linker script ensures the kernel is loaded at or above the standard protected-mode starting address of $1\text{ MB}$ ($0\times00100000$)
***Code Snippet:*** Setting the Magic NumberCode snippetloader:
``` assembly 
  mov eax, 0xCAFEBABE ; Place the number 0xCAFEBABE in the register eax

; ... stack setup and call to C kernel follow in Task 2 ...

.loop:
jmp .loop           ; Loop forever (original Task 1 exit)
``` 

---

### ⚙️ Task 2: Calling C from Assembler

This task focused on setting up the execution environment for C and transferring control from the Assembly bootloader (`loader.asm`) to the C kernel entry point (`kernel_main`).

#### Implementation Details

* **Stack Setup:**
* The Assembly code initializes the **Stack Pointer (ESP)** to a safe memory location (`0x000F0000`), which is necessary for C functions to handle local variables and function calls.
* **Control Transfer:** The instruction `call kernel_main` pushes the return address onto the stack and jumps to the C function.
* **C Kernel (`source/kernel.c`):** This file contains the entry point `kernel_main` and the implemented C functions.

**Code Snippet: Assembly Transition to C**
```assembly
loader:
mov eax, 0xCAFEBABE ; Task 1 confirmation

mov esp, 0x000F0000 ; Set up the stack pointer for C execution

extern kernel_main
call kernel_main    ; Transfer control to the C kernel

.loop:
jmp .loop           ; Safety loop
``` 

### C Function Implementations

The following C functions were implemented and called from `kernel_main` to verify the C environment:

* `sum_of_three(int a, int b, int c)` 
* `square(int x)` 
* `max_of_two(int x, int y)` 

---

### 🎨 Task 3: Framebuffer Driver and I/O

This task involved implementing a basic I/O subsystem by creating a **Framebuffer driver** (`drivers/fb.c`) for text mode output, allowing the kernel to display strings and numerical values[cite: 46].

#### Implementation Details

* **Framebuffer Access (Memory-Mapped I/O):**
    * The **VGA text mode memory** starts at $0\times\text{B8000}$.
    * Writing to this address updates the screen.
    * Each character cell is **2 bytes**: (Character ASCII | Color Byte).
* **Cursor Control (I/O Ports):**
    * The cursor position is controlled using hardware I/O ports via the assembly instruction `outb`.
    * Port $0\times3\text{D}4$ is the **Command Register**.
    * Port $0\times3\text{D}5$ is the **Data Register**.

**Code Snippet: I/O Port Communication (`outb` helper)**
```c
static void outb(unsigned short port, unsigned char data) {
// "outb %1, %w0" is the assembly instruction
__asm__ __volatile__ ("outb %1, %w0" : : "dN" (port), "a" (data));
}
``` 

#### 2D API Implementation

The following 2D API functions were implemented in `drivers/fb.c`:

* `void fb_move(unsigned short x, unsigned short y)`: Moves the cursor using I/O ports.
* `void fb_clear()`: Clears the entire screen.
* `void fb_set_color(unsigned char fg, unsigned char bg)`: Sets the foreground and background color.
* `void fb_write_char(char c)`: Writes a character, handling newline/scrolling.
* `void fb_write_string(const char *s)`: Prints a null-terminated string.
* `void fb_write_dec(int n)`: Prints an integer in decimal format (required for Task 2 results).

#### Testing and QEMU Curses Mode

The `kernel_main` function was modified to display the numerical results from the Task 2 C functions, clear the screen, set colors, and print descriptive strings.

The `Makefile`'s `run` command was updated to use **QEMU Curses mode** (`-curses`) and enable the **Telnet monitoring service** on port `45454`. This setup is required because Curses mode disables keyboard input like `Ctrl+C`.

To quit the kernel, a separate terminal must be opened to run `telnet 45454`, followed by the command `quit`.

---
# Worksheet 2 part 2 Implementation
This document serves as the documentation for Worksheet 2, covering the extension of the Framebuffer driver (Part 1) and the implementation of Interrupt Handling and a Command Line Interface (CLI) (Part 2).    
## Part 1: Framebuffer (FB) Driver Extension
The basic framebuffer driver was extended to a complete 2D API, allowing the kernel to control cursor position, text color, and output strings. <br>
***.Key Files :*** `drivers/fb.c`, `drivers/fb.h`. <br>
***Core Framebuffer API :*** The API provides high-level functions to manage the text mode VRAM (Video RAM) and cursor state. <br>
**Function Description Implementation Details** `fb_write_char` Writes a character to the VRAM at the current position.Handles scrolling, newline (\n), and backspace         (\b).<br>
* `fb_print(str)` : Prints a null-terminated string.Iterates over the string, calling `fb_write_char` for each character.
* `fb_move(x, y)`: Sets the cursor position.Communicates with the VGA controller registers (0x3D4, 0x3D5) to update the cursor position
* `fb_set_color(fg, bg)` : Sets the foreground and background color.Updates global color variables used by `fb_write_char`.
* `fb_clear()` : Clears the screen.Iterates through VRAM, setting all cells to a blank space character with the default color.
***Code Snippet:*** Cursor Control (fb_move)This snippet demonstrates low-level I/O port communication to manipulate the hardware cursor.
```c 
    // In drivers/fb.c
    void fb_move(unsigned short x, unsigned short y) {
      // Calculate the linear position (0 to 1999)
      unsigned short pos = y * 80 + x;

      // Send the high byte of the position
      outb(0x3D4, 14); // Cursor Location High Register 
      outb(0x3D5, (unsigned char)(pos >> 8));

      // Send the low byte of the position
      outb(0x3D4, 15); // Cursor Location Low Register 
      outb(0x3D5, (unsigned char)pos);
  }
```
---
## Part 2: Interrupts and Command Line Interface (CLI)
This section details the setup of the interrupt system and the implementation of the main application logic.
***the terminal Task 1 & 2 :*** 
Interrupt Handling and Keyboard DriverThe system was configured to receive keyboard input asynchronously using interrupts (IRQ1).<br>
***Key Files:***   `drivers/interrupt.c`, `drivers/pic.c`, `source/interrupt_asm.s`, `drivers/keyboard.c`.<br>
***Interrupt Flow PIC Remapping:***    `pic_remap()` was called to map IRQs to the range `0x20` to `0x2F` to avoid CPU exceptions. <br>
***IDT Setup:***    The Interrupt Descriptor Table (IDT) was initialized and loaded using `lidt`. <br>
***Keyboard Handler:***   When a key is pressed, the CPU executes the assembly stub, which calls the C handler `interrupt_handler`. <br>
***Buffer Filling:***   If the interrupt is from the keyboard (IRQ1), `interrupt_handler` reads the scancode, converts it to `ASCII`, and places it into the global circular buffer, `input_buffer`. <br>
### Code Snippet: Keyboard Buffer Update
```c
u8int ascii = keyboard_scan_code_to_ascii(input); 
if (ascii != 0) {
    // Add character to the buffer
    input_buffer[write_index] = ascii;
    // Advance index using modulo arithmetic for circular buffer
    write_index = (write_index + 1) % INPUT_BUFFER_SIZE;
}
// After handling, MUST acknowledge the PIC 
(pic_acknowledge(interrupt));
```

## Task 3: Command Interpreter (Terminal) :
The terminal acts as the shell, reading from the interrupt-driven buffer and executing commands.
The core challenge was implementing safe buffer reading and command parsing. <br>
***Key Files:***   `drivers/terminal.c`, `drivers/terminal.h`. <br>
***Synchronization getc():***  The `getc()` function is the critical path between the asynchronous interrupt code and the synchronous terminal loop. It uses interrupt control functions `(cli/sti)` to prevent concurrent modification of the buffer indices.
``` c
s8int getc() {
    s8int c;

    // 1. Wait until character is available
    while (read_index == write_index) {
        // Spin lock 
    }

    // 2. Critical Section: Disable interrupts to safely access the buffer
    disable_hardware_interrupts(); 

    c = input_buffer[read_index];
    read_index = (read_index + 1) % INPUT_BUFFER_SIZE; 

    // 3. Re-enable interrupts
    enable_hardware_interrupts(); 

    return c; 
}
```
### Command Execution Flow
The `terminal_run()` function implements an infinite loop that Displays the prompt `(>)Repeatedly calls getc()`, echoing input to the screen.On receiving a newline (\n), it executes `execute_command()`. `execute_command()` uses a simple string comparison against a struct command table to dispatch control to the appropriate handler function.
### CommandHandler Function Description :
* help : it Displays a list of all available commands.
```bash
cmd_help
```
* version : it Displays the kernel version string.
```bash
cmd_version
```
* shutdown :It prints a shutdown message and enters a halt loop.
```bash
cmd_shutdown
```
## Build and Execution Instructions :
The kernel is built using `gcc` (32-bit compilation) and `nasm` for assembly files, orchestrated by the `Makefile`.
***Prerequisites*** :
```bash
GCC #(with 32-bit support)
NASM
QEMU  #(for running the kernel)
Telnet #(for exiting QEMU)
Build Commands
```
Clean up previous build artifacts.
```bash
make clean
``` 
# Compile the kernel and linker (creates iso/boot/kernel.elf)
```bash
make
``` 
Run Command (with Serial Console for Safe Exit)To run the kernel and ensure a way to quit QEMU, the serial port is connected to a TCP server on port 4545435.
```bash
# Run QEMU with the kernel and serial port configuration
qemu-system-i386 -kernel iso/boot/kernel.elf -serial tcp::45454,server,nowait
```
### Quitting QEMU : 
* Open a new terminal window
* Connect to the QEMU serial console: `telnet 4545437`.
* Type `quit` and press `Enter` to exit the QEMU process.
