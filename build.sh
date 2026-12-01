#!/bin/bash

GCCARGS="-m32 -ffreestanding -Wall -Wextra -nostdlib -fno-builtin -fno-stack-protector -Iinclude"

nasm -f elf32 src/boot.asm -o build/boot.o
nasm -f elf32 src/io.asm -o build/io.o
gcc -c src/kernel.c -o build/kernel.o $GCCARGS
gcc -c src/vga.c -o build/vga.o $GCCARGS
ld -m elf_i386 -T src/linker.ld -nostdlib -o build/kernel.elf \
	build/boot.o \
	build/kernel.o \
	build/io.o \
	build/vga.o
mkdir -p isodir/boot/grub
cp build/kernel.elf isodir/boot/kernel.elf
cp grub.cfg isodir/boot/grub/grub.cfg
grub-mkrescue -o cdrom.iso isodir
rm -rf isodir
qemu-system-i386 -cdrom cdrom.iso
