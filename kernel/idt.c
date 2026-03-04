#include "idt.h"
#include "io.h"


extern void keyboard_callback(); 

struct idt_entry {
    unsigned short base_low;
    unsigned short sel;
    unsigned char always0;
    unsigned char flags;
    unsigned short base_high;
} __attribute__((packed));

struct idt_ptr {
    unsigned short limit;
    unsigned int base;
} __attribute__((packed));


extern void isr0();
extern void isr1();
extern void irq0();
extern void irq1();
extern void idt_load(struct idt_ptr* ptr); 

struct idt_entry idt[256];
struct idt_ptr idtp;

void idt_set_gate(int num, unsigned long base, unsigned short sel, unsigned char flags)
{
    idt[num].base_low = base & 0xFFFF;
    idt[num].base_high = (base >> 16) & 0xFFFF;
    idt[num].sel = sel;
    idt[num].always0 = 0;
    idt[num].flags = flags;
}

void isr_handler()
{
    
}


void idt_init()
{
    idtp.limit = sizeof(struct idt_entry) * 256 - 1;
    idtp.base = (unsigned int)&idt;
	idt_set_gate(32, (unsigned int)irq0, 0x08, 0x8E);
    idt_set_gate(33, (unsigned int)irq1, 0x08, 0x8E);

   __asm__ volatile ("lidt (%0)" : : "r" (&idtp));
}
