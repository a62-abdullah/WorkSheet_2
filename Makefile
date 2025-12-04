# Variables
FB_C = drivers/fb.c
FB_O = build/fb.o
TARGET_ARCH = i386
AS = nasm
CC = gcc
LD = ld
CFLAGS = -m32 -nostdlib -ffreestanding
QEMU = qemu-system-$(TARGET_ARCH)
KERNEL_ASM = source/loader.asm
KERNEL_O = build/loader.o
KERNEL_ELF = iso/boot/kernel.elf
KERNEL_C = source/kernel.c
KERNEL_C_O = build/kernel.o
LINKER_SCRIPT = source/link.ld
ISO_NAME = os.iso
GRUB_CONFIG = iso/boot/grub/grub.cfg
GRUB_DIR = iso/boot/grub
TERMINAL_C = drivers/terminal.c
TERMINAL_O = build/terminal.o
IO_O = build/io.o
TYPES_H = drivers/type.h # Only header, not an object
HW_ENABLER_O = build/hardware_interrupt_enabler.o
PIC_O = build/pic.o
INT_HANDLERS_O = build/interrupt_handlers.o
INT_ASM_O = build/interrupt_asm.o
INTERRUPTS_O = build/interrupt.o
KEYBOARD_O = build/keyboard.o

# Create a build directory for object files
BUILD_DIR = build
$(shell mkdir -p $(BUILD_DIR))
KERNEL_OBJS = $(KERNEL_O) $(KERNEL_C_O) $(FB_O) \
		$(IO_O) $(HW_ENABLER-O) $(PIC_O) $(INT_HANDLERS_O) \
		$(INT_ASM_O) $(INTERRUPTS_O) $(KEYBOARD_O) $(TERMINAL_O) 

.PHONY: all clean run build_iso


all: $(ISO_NAME)

# 1. Compile: Assemble the kernel
$(KERNEL_O): $(KERNEL_ASM)
	$(AS) -f elf -o $@ $<
$(KERNEL_C_O) : $(KERNEL_C)
	@echo "--- Compiling C file : $< ---"
	$(CC) $(CFLAGS) -I. -c $< -o  $@
$(FB_O) : $(FB_C) drivers/fb.h
	@echo "--- Compiling Driver file : $< ---"
	$(CC) -m32 -nostdlib -ffreestanding -I.  -c $< -o $@


# 2. Link: Link the object file into the kernel executable
$(KERNEL_ELF): $(KERNEL_OBJS) $(LINKER_SCRIPT)
	@echo "-- Linking kernel --- "
	$(LD) -m elf_$(TARGET_ARCH) -T $(LINKER_SCRIPT) -o $@ $(KERNEL_OBJS)

# 3. Create ISO: Create the bootable ISO image
$(ISO_NAME): $(KERNEL_ELF) $(GRUB_CONFIG)
	@echo "--- installing GRUB 2 files to ISO structure --- "
	grub-mkrescue -o $@ iso
	@echo "--- ISO image $@ created successfully. ---"
$(TERMINAL_O) : $(TERMINAL_C) drivers/terminal.h drivers/interrupts.h
	@echo "--- Compiling Terminal : $< ---"
	$(CC) -m32 -nostdlib -ffreestanding -I. -c $< -o $@
# The 'build_iso' rule is for creating the ISO without running
build_iso: $(ISO_NAME)

build/%.o: source/%.s
	@echo "--- Assembling I/O file : $< ---"
	$(AS) -f elf -o $@ $<

build/%.o: drivers/%.c
	@echo "--- Compiling Driver file: $< ---"
	$(CC) $(CFLAGS) -I. -c $< -o $@
build/interrupt.o: drivers/interrupt.c
	gcc -m32 -nostdlib -ffreestanding -I. -c drivers/interrupt.c -o build/interrupt.o
# The 'run' rule loads and runs the ISO image [cite: 159]
run: $(ISO_NAME)
	@echo "--- Running in QEMU Curses Mode ---"
	@echo "--- To quit open a new terminal --"
	# The -d cpu option logs CPU register changes to logQ.txt [cite: 153]
	#qemu-system-i386 -kernel iso/boot/kernel.elf -serial tcp::45454,server,nowait -kernel-cmdline ""	
	$(QEMU) -display curses -monitor telnet::45454,server,nowait -serial mon:stdio -boot d -cdrom $(ISO_NAME) -m 32 
# Clean up all generated files
clean:
	rm -rf $(BUILD_DIR) $(ISO_NAME) $(KERNEL_ELF) logQ.txt
