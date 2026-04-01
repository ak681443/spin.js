# ============================================================================
# Linux From Scratch - Build System
# Builds a bootable OS image from assembly and C sources
# ============================================================================

# Cross-compiler toolchain (use system gcc for i386 target)
CC = i686-elf-gcc
LD = i686-elf-ld
ASM = nasm
OBJCOPY = i686-elf-objcopy

# If cross-compiler not available, try regular gcc with -m32
CC_FALLBACK = gcc -m32 -ffreestanding
LD_FALLBACK = ld -m elf_i386

# Compiler flags
CFLAGS = -ffreestanding -fno-exceptions -fno-builtin -nostdlib \
         -Wall -Wextra -I include -O2 -m32
LDFLAGS = -T linker.ld -nostdlib

# Source files
ASM_SOURCES = boot/boot.asm boot/kernel_entry.asm kernel/isr.asm
C_SOURCES = kernel/kernel.c kernel/idt.c \
            drivers/vga.c drivers/keyboard.c drivers/timer.c \
            lib/string.c lib/memory.c \
            fs/ramfs.c \
            shell/shell.c

# Object files
C_OBJECTS = $(C_SOURCES:.c=.o)
ASM_OBJECTS = boot/kernel_entry.o kernel/isr.o

# Output
BOOT_BIN = boot/boot.bin
KERNEL_BIN = kernel.bin
OS_IMAGE = lfs.img

# ============================================================================
# Build targets
# ============================================================================

.PHONY: all clean run debug

all: $(OS_IMAGE)

# Assemble bootloader (16-bit raw binary)
$(BOOT_BIN): boot/boot.asm
	$(ASM) -f bin $< -o $@

# Assemble kernel entry point
boot/kernel_entry.o: boot/kernel_entry.asm
	$(ASM) -f elf32 $< -o $@

# Assemble ISR stubs
kernel/isr.o: kernel/isr.asm
	$(ASM) -f elf32 $< -o $@

# Compile C sources
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@ 2>/dev/null || \
	$(CC_FALLBACK) $(CFLAGS) -c $< -o $@

# Link kernel
$(KERNEL_BIN): $(ASM_OBJECTS) $(C_OBJECTS)
	$(LD) $(LDFLAGS) -o $@ $^ 2>/dev/null || \
	$(LD_FALLBACK) $(LDFLAGS) -o $@ $^

# Create bootable disk image
$(OS_IMAGE): $(BOOT_BIN) $(KERNEL_BIN)
	cat $(BOOT_BIN) $(KERNEL_BIN) > $@
	# Pad to at least 32KB for QEMU
	truncate -s 32K $@ 2>/dev/null || \
	dd if=/dev/zero bs=1 count=$$((32768 - $$(wc -c < $@))) >> $@ 2>/dev/null

# Run in QEMU
run: $(OS_IMAGE)
	qemu-system-i386 -drive format=raw,file=$(OS_IMAGE) -monitor stdio

# Run with GDB debug support
debug: $(OS_IMAGE)
	qemu-system-i386 -drive format=raw,file=$(OS_IMAGE) -s -S &
	gdb -ex "target remote localhost:1234" -ex "set architecture i386"

# Clean build artifacts
clean:
	rm -f $(BOOT_BIN) $(KERNEL_BIN) $(OS_IMAGE)
	rm -f $(C_OBJECTS) $(ASM_OBJECTS)
	rm -f boot/*.o kernel/*.o drivers/*.o lib/*.o fs/*.o shell/*.o
