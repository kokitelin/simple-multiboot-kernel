#include <types.h>
#include <io.h>
#include <vga.h>
 
void Kmain(void) 
{
	VGA_ClearScreen();

	VGA_PrintString("Hello, World!\n");
}