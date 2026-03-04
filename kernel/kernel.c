#include "idt.h"
#include "io.h"

extern void pic_remap();

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000

unsigned int cursor_x = 0;
unsigned int cursor_y = 0;

void scroll()
{
    if (cursor_y < VGA_HEIGHT)
        return;

    char *vga = (char*)VGA_MEMORY;

    for (int i = 0; i < (VGA_HEIGHT - 1) * VGA_WIDTH * 2; i++)
        vga[i] = vga[i + VGA_WIDTH * 2];

    for (int i = (VGA_HEIGHT - 1) * VGA_WIDTH * 2;
         i < VGA_HEIGHT * VGA_WIDTH * 2; i += 2)
    {
        vga[i] = ' ';
        vga[i+1] = 0x07;
    }

    cursor_y = VGA_HEIGHT - 1;
}

void put_char(char c, unsigned char color)
{
    char *vga = (char*)VGA_MEMORY;

    if (c == '\n')
    {
        cursor_x = 0;
        cursor_y++;
        scroll();
        return;
    }

    if (c == '\b')
    {
        if (cursor_x > 0)
        {
            cursor_x--;
            int pos = (cursor_y * VGA_WIDTH + cursor_x) * 2;
            vga[pos] = ' ';
            vga[pos+1] = 0x07;
        }
        return;
    }

    int pos = (cursor_y * VGA_WIDTH + cursor_x) * 2;
    vga[pos] = c;
    vga[pos+1] = color;

    cursor_x++;

    if (cursor_x >= VGA_WIDTH)
    {
        cursor_x = 0;
        cursor_y++;
        scroll();
    }
}

void print_string(const char* str, unsigned char color)
{
    for (int i = 0; str[i] != 0; i++)
        put_char(str[i], color);
}

void clear_screen()
{
    char *vga = (char*)VGA_MEMORY;

    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT * 2; i += 2)
    {
        vga[i] = ' ';
        vga[i+1] = 0x07;
    }

    cursor_x = 0;
    cursor_y = 0;
}

/* KEYBOARD */

char scancode_table[128] =
{
    0,27,'1','2','3','4','5','6','7','8',
    '9','0','-','=', '\b','\t',
    'q','w','e','r','t','y','u','i','o','p',
    '[',']','\n',0,
    'a','s','d','f','g','h','j','k','l',';',
    '\'','`',0,
    '\\','z','x','c','v','b','n','m',',','.',
    '/',0,'*',0,' '
};

void keyboard_callback()
{
    unsigned char scancode = inb(0x60);

    if (scancode & 0x80)
        return;

    char c = scancode_table[scancode];

    if (c)
        put_char(c, 0x0F);

    outb(0x20, 0x20);
}

/* KERNEL MAIN */

void kernel_main()
{
    clear_screen();

    cursor_y = 5;
    print_string(" _____     _                 ____  ____  \n", 0x0A);
    print_string("|_   _|   | |               / __ \\/ ___| \n", 0x0A);
    print_string("  | |  ___| |__   __ _ _ __| |  | \\___ \\ \n", 0x0A);
    print_string("  | | / __| '_ \\ / _` | '_ \\ |  | |   \\ \\\n", 0x0A);
    print_string(" _| |_\\__ \\ | | | (_| | | | | |__| |___/ /\n", 0x0A);
    print_string("|_____|___/_| |_|\\__,_|_| |_|\\____/|____/ \n", 0x0A);

    print_string("\nISHAN OS v0.1--Ishan Organisation--All Rights Reserved\n\n", 0x0B);

    print_string("ishanos> ", 0x0E);

    pic_remap();
    idt_init();

    __asm__ volatile("sti");

    while (1);
}
