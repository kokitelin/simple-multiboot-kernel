section .text

global outb
outb:
	push ebp
	mov ebp, esp
	mov dx, [ebp + 8]
	mov al, [ebp + 12]
	out dx, al
	pop ebp
	ret

global inb
inb:
	push ebp
	mov ebp, esp
	mov dx, [ebp + 8]
	in al, dx
	pop ebp
	ret