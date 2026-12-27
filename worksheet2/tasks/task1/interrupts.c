#include "interrupts.h"
#include "pic.h"
#include "io.h"
#include "framebuffer.h"
#include "keyboard.h"
#include "input_buffer.h"

#define INTERRUPTS_DESCRIPTOR_COUNT 256
#define INTERRUPTS_KEYBOARD 33

struct IDTDescriptor idt_descriptors[INTERRUPTS_DESCRIPTOR_COUNT];
struct IDT idt;

static void interrupts_init_descriptor(u32int index, u32int address)
{
    idt_descriptors[index].offset_low = (u16int)(address & 0xFFFF);
    idt_descriptors[index].offset_high = (u16int)((address >> 16) & 0xFFFF);
    idt_descriptors[index].segment_selector = 0x08;
    idt_descriptors[index].reserved = 0;
    idt_descriptors[index].type_and_attr = 0x8E;
}

void interrupts_install_idt(void)
{
    u32int i;
    for (i = 0; i < INTERRUPTS_DESCRIPTOR_COUNT; i++) {
        idt_descriptors[i].offset_low = 0;
        idt_descriptors[i].offset_high = 0;
        idt_descriptors[i].segment_selector = 0;
        idt_descriptors[i].reserved = 0;
        idt_descriptors[i].type_and_attr = 0;
    }

    /* The keyboard descriptor is the only vector used by this worksheet. */

    interrupts_init_descriptor(INTERRUPTS_KEYBOARD, (u32int)interrupt_handler_33);

    idt.address = (u32int)&idt_descriptors;
    idt.size = (u16int)(sizeof(struct IDTDescriptor) * INTERRUPTS_DESCRIPTOR_COUNT - 1);
    load_idt((u32int)&idt);

    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);
    outb(PIC_1_DATA, inb(PIC_1_DATA) & (u8int)~(1u << 1));
}

void interrupt_handler(u32int interrupt)
{
    u8int input;
    u8int ascii;

    if (interrupt == INTERRUPTS_KEYBOARD) {
        while (inb(0x64) & 1) {
            input = keyboard_read_scan_code();
            if (!(input & 0x80)) {
                ascii = keyboard_scan_code_to_ascii(input);
                if (ascii != 0) {
                    int line_mode = input_buffer_uses_line_mode();
                    input_buffer_put(ascii);
                    if (!line_mode) {
                        if (ascii == '\b')
                            fb_backspace();
                        else if (ascii == '\n')
                            fb_newline();
                        else
                            fb_putchar((char)ascii);
                    }
                }
            }
        }
        pic_acknowledge(interrupt);
    }
}
