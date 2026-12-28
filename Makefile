BUILD = bin/
SRC = src/
INCLUDE = src/include/

all: build link makeiso run 

build:
	nasm -f elf32 $(SRC)boot/boot.asm -o $(BUILD)boot.o
	gcc -m32 -ffreestanding -fno-pie -fno-stack-protector -c $(SRC)kernel.c -o $(BUILD)kernel.o
	gcc -m32 -ffreestanding -fno-pie -fno-stack-protector -c $(INCLUDE)print.c -o $(BUILD)print.o
	gcc -m32 -ffreestanding -fno-pie -fno-stack-protector -c $(INCLUDE)keyboard.c -o $(BUILD)keyboard.o
	gcc -m32 -ffreestanding -fno-pie -fno-stack-protector -c $(INCLUDE)util.c -o $(BUILD)util.o
	gcc -m32 -ffreestanding -fno-pie -fno-stack-protector -c $(INCLUDE)time.c -o $(BUILD)time.o

link:
	ld -m elf_i386 -T link.ld -o $(BUILD)kernel.elf $(BUILD)boot.o $(BUILD)kernel.o $(BUILD)print.o $(BUILD)util.o $(BUILD)keyboard.o $(BUILD)time.o
	grub-file --is-x86-multiboot $(BUILD)kernel.elf

makeiso:
	mkdir -p $(BUILD)isodir/boot/grub

	cp $(BUILD)kernel.elf $(BUILD)isodir/boot/kernel.elf
	cp $(SRC)grub/grub.cfg $(BUILD)isodir/boot/grub/grub.cfg

	grub-mkrescue -o $(BUILD)kernel.iso $(BUILD)isodir


run:
	qemu-system-i386 -cdrom $(BUILD)kernel.iso -m 256M







