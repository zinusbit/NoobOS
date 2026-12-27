BUILD = bin/
SRC = src/
INCLUDE = src/include/

all: build run

build:
	nasm -f elf32 $(SRC)boot/boot.asm -o $(BUILD)boot.o
	gcc -m32 -c $(SRC)kernel.c -o $(BUILD)kernel.o
	gcc -m32 -c $(INCLUDE)print.c -o $(BUILD)print.o
	ld -m elf_i386 -T link.ld -o $(BUILD)kernel.bin $(BUILD)boot.o $(BUILD)kernel.o $(BUILD)print.o

run:
	qemu-system-x86_64 -kernel $(BUILD)kernel.bin







