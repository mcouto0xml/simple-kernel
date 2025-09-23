AS=nasm
CC=i386-elf-gcc
LD=i386-elf-ld
OBJCOPY=objcopy

all: os-image.bin

bootloader.bin: bootloader.asm
	$(AS) -f bin bootloader.asm -o bootloader.bin

kernel_entry.o: kernel_entry.asm
	$(AS) -f elf32 kernel_entry.asm -o kernel_entry.o

kernel.o: kernel.c
	$(CC) -m32 -ffreestanding -fno-builtin -nostdlib -c kernel.c -o kernel.o

kernel.elf: kernel_entry.o kernel.o
	$(LD) -m elf_i386 -Ttext 0x10000 -o kernel.elf kernel_entry.o kernel.o

kernel.bin: kernel.elf
	$(OBJCOPY) -O binary kernel.elf kernel.bin

os-image.bin: bootloader.bin kernel.bin
	cat bootloader.bin kernel.bin > os-image.bin

run: os-image.bin
	qemu-system-i386 -drive format=raw,file=os-image.bin

clean:
	rm -f *.bin *.o *.elf os-image.bin
