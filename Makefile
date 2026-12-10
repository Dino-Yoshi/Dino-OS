.DEFAULT_GOAL := kernel.elf
.PHONY: run clean
# make file
# target: dependencies
# 	instr:
# assembly target
boot/entry.o: boot/entry.asm
	nasm -f elf32 boot/entry.asm -o boot/entry.o

# c comp target
kernel/kernel.o: kernel/kernel.c
	gcc -m32 -ffreestanding -fno-pie -fno-stack-protector -c kernel/kernel.c -o kernel/kernel.o

# linking target
kernel.elf: boot/entry.o kernel/kernel.o
	ld -m elf_i386 -T linker.ld -o kernel.elf boot/entry.o kernel/kernel.o

# run
run: kernel.elf
	qemu-system-i386 -kernel kernel.elf

# clean
clean:
	rm -f boot/entry.o kernel/kernel.o kernel.elf

