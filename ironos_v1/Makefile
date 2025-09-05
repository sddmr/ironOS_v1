# IronOS minimal framebuffer kernel (Multiboot2, i386)
TARGET := kernel.elf
ISO    := ironos.iso

CC := gcc
LD := ld
AS := nasm

CFLAGS := -std=gnu11 -ffreestanding -O2 -Wall -Wextra -m32 -fno-pic -fno-builtin -fno-stack-protector -nostdlib -fno-asynchronous-unwind-tables -fno-exceptions
LDFLAGS := -m elf_i386 -T linker.ld -nostdlib
ASFLAGS := -felf32

SRCS_C := kernel/kernel.c kernel/framebuffer.c kernel/font8x8.c
SRCS_S := kernel/boot.s

OBJS := $(SRCS_S:.s=.o) $(SRCS_C:.c=.o)

.PHONY: all clean run iso

all: $(TARGET)

$(TARGET): $(OBJS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

kernel/%.o: kernel/%.c
	$(CC) $(CFLAGS) -Ikernel -c $< -o $@

kernel/%.o: kernel/%.s
	$(AS) $(ASFLAGS) $< -o $@

iso: $(TARGET)
	mkdir -p iso/boot/grub
	cp $(TARGET) iso/boot/$(TARGET)
	cp boot/grub/grub.cfg iso/boot/grub/grub.cfg
	grub-mkrescue -o $(ISO) iso

run: iso
	qemu-system-i386 -cdrom $(ISO)

clean:
	rm -rf $(TARGET) $(OBJS) iso $(ISO)
