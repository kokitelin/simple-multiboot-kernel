extern Kmain

FLAGS equ (1 << 0) | (1 << 1)
MAGIC equ 0x1BADB002
CHECKSUM equ -(MAGIC + FLAGS)

section .multiboot
align 4
dd MAGIC
dd FLAGS
dd CHECKSUM

section .bss
align 16
stack_bottom:
resb 4096
stack_top:

section .text
global _start
_start:
	mov esp, stack_top
	call Kmain
	cli
Halt_Loop:
	hlt
	jmp Halt_Loop
