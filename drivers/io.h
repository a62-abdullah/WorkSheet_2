// drivers/io.h
#ifndef INCLUDE_IO_H
#define INCLUDE_IO_H
void outb(unsigned short port, unsigned char data);
// This prototype is for the assembly function in source/io.s
unsigned char inb(unsigned short port);
extern void enable_hardware_interrupts();
extern void disable_hardware_interrupts();
// If you did not put outb in your fb.c, you would define it here:
// void outb(unsigned short port, unsigned char data); 

#endif /* INCLUDE_IO_H */
