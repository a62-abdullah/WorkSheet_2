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
