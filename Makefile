# Makefile for Tiny OS (Task 1)


# Variables
FB_C = drivers/fb.c
FB_O = build/fb.o
TARGET_ARCH = i386
AS = nasm
CC = gcc
LD = ld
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

# Create a build directory for object files
BUILD_DIR = build
$(shell mkdir -p $(BUILD_DIR))
KERNEL_OBJS = $(KERNEL_O) $(KERNEL_C_O) $(FB_O)
.PHONY: all clean run build_iso

all: $(ISO_NAME)

# 1. Compile: Assemble the kernel
$(KERNEL_O): $(KERNEL_ASM)
	$(AS) -f elf -o $@ $<
$(KERNEL_C_O) : $(KERNEL_C)
	@echo "--- Compiling C file : $< ---"
	$(CC) -m32 -nostdlib -ffreestanding -I. -c $< -o  $@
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

# The 'build_iso' rule is for creating the ISO without running
build_iso: $(ISO_NAME)

# The 'run' rule loads and runs the ISO image [cite: 159]
run: $(ISO_NAME)
	@echo "--- Running in QEMU Curses Mode ---"
	@echo "--- To quit open a new terminal --"
	# The -d cpu option logs CPU register changes to logQ.txt [cite: 153]
	$(QEMU) -display curses -monitor telnet::45454,server,nowait -serial mon:stdio -boot d -cdrom $(ISO_NAME) -m 32

# Clean up all generated files
clean:
	rm -rf $(BUILD_DIR) $(ISO_NAME) $(KERNEL_ELF) logQ.txt
