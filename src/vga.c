#include <types.h>
#include <io.h>
#include <vga.h>

uint8_t* vga_mem = (uint8_t*)0xb8000; 
uint16_t vga_col = 0;
uint16_t vga_row = 0;

void VGA_UpdateCursor()
{
	uint16_t pos = vga_row * 80 + vga_col;
	outb(0x3D4, 0x0F);
	outb(0x3D5, (uint8_t)(pos & 0xFF));
	outb(0x3D4, 0x0E);
	outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

void VGA_ClearScreen()
{
	for (int i = 0; i < 80 * 25; i++) 
	{
		vga_mem[i * 2] = ' ';
		vga_mem[i * 2 + 1] = 0x0F; // White on black
	}
	vga_col = 0;
	vga_row = 0;
}

void VGA_Newline()
{
	vga_col = 0;
	vga_row++;
	if (vga_row == 25) 
	{
		vga_row = 0;
	}
}

void VGA_PrintChar(char c) 
{
	if (c == '\n') 
	{
		VGA_Newline();
		VGA_UpdateCursor();
		return;
	}
	vga_mem[(vga_row * 80 + vga_col) * 2] = c;
	vga_mem[(vga_row * 80 + vga_col) * 2 + 1] = 0x0F;

	vga_col++;
	if (vga_col == 80)
	{
		VGA_Newline();
	}
	VGA_UpdateCursor();
}

void VGA_PrintString(const char *str) 
{
	while (*str) 
	{
		VGA_PrintChar(*str);
		str++;
	}
}