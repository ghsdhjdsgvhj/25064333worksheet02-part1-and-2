#include "input_buffer.h"
#include "framebuffer.h"

#define INPUT_BUFFER_SIZE 256
#define INTERRUPT_FLAG 0x200

static volatile u8int input_buffer[INPUT_BUFFER_SIZE];
static volatile u32int input_head = 0;
static volatile u32int input_tail = 0;
static volatile u32int input_count = 0;
static volatile u32int input_overflowed = 0;
static volatile u32int input_overflow_reported = 0;
static volatile u32int input_overflow_line_ended = 0;
static volatile u32int line_input_mode = 0;

static u32int interrupt_save_disable(void)
{
    u32int flags;
    __asm__ volatile("pushfl\n\tpopl %0\n\tcli" : "=r"(flags) : : "memory");
    return flags;
}

static void interrupt_restore(u32int flags)
{
    __asm__ volatile("pushl %0\n\tpopfl" : : "r"(flags) : "memory", "cc");
}

static int input_is_ready(void)
{
    return input_count > 0 ||
           (input_overflowed &&
            (!input_overflow_reported || input_overflow_line_ended));
}

int input_buffer_put(u8int value)
{
    u32int flags = interrupt_save_disable();

    if (input_overflowed)
    {
        if (value == '\n')
            input_overflow_line_ended = 1;
        interrupt_restore(flags);
        return 0;
    }

    if (input_count == INPUT_BUFFER_SIZE)
    {
        input_head = 0;
        input_tail = 0;
        input_count = 0;
        input_overflowed = 1;
        input_overflow_reported = 0;
        input_overflow_line_ended = value == '\n';
        interrupt_restore(flags);
        return 0;
    }

    input_buffer[input_head] = value;
    input_head = (input_head + 1) % INPUT_BUFFER_SIZE;
    input_count++;

    interrupt_restore(flags);
    return 1;
}

void input_buffer_set_line_mode(int enabled)
{
    u32int flags = interrupt_save_disable();
    line_input_mode = enabled != 0;
    interrupt_restore(flags);
}

int input_buffer_uses_line_mode(void)
{
    u32int flags = interrupt_save_disable();
    int enabled = line_input_mode != 0;
    interrupt_restore(flags);
    return enabled;
}

int getc(void)
{
    u32int flags = interrupt_save_disable();
    int result = -1;

    if (input_count > 0)
    {
        result = input_buffer[input_tail];
        input_tail = (input_tail + 1) % INPUT_BUFFER_SIZE;
        input_count--;
    }
    else if (input_overflowed && !input_overflow_reported)
    {
        input_overflow_reported = 1;
        result = INPUT_BUFFER_OVERFLOW;
    }
    else if (input_overflowed && input_overflow_line_ended)
    {
        input_overflowed = 0;
        input_overflow_reported = 0;
        input_overflow_line_ended = 0;
        result = '\n';
    }

    interrupt_restore(flags);
    return result;
}

static int wait_for_input(void)
{
    u32int flags = interrupt_save_disable();

    if (input_is_ready())
    {
        interrupt_restore(flags);
        return 1;
    }

    if ((flags & INTERRUPT_FLAG) == 0)
    {
        interrupt_restore(flags);
        return 0;
    }

    /* Avoid an IRQ arriving between the empty check and the halt. */
    __asm__ volatile("sti\n\thlt" : : : "memory");
    return 1;
}

int readline(char *buffer, u32int size)
{
    u32int length = 0;
    int overflowed_line = 0;

    if (!buffer || size == 0)
        return -1;

    buffer[0] = '\0';

    while (1)
    {
        int ch = getc();

        if (ch == -1)
        {
            if (!wait_for_input())
            {
                while (length > 0)
                {
                    fb_backspace();
                    length--;
                }
                buffer[0] = '\0';
                return -1;
            }
            continue;
        }

        if (ch == INPUT_BUFFER_OVERFLOW)
        {
            while (length > 0)
            {
                fb_backspace();
                length--;
            }
            buffer[0] = '\0';
            overflowed_line = 1;
            continue;
        }

        if (ch == '\n')
        {
            fb_newline();
            buffer[length] = '\0';
            return overflowed_line ? INPUT_BUFFER_OVERFLOW : (int)length;
        }

        if (overflowed_line)
            continue;

        if (ch == '\b')
        {
            if (length > 0)
            {
                length--;
                buffer[length] = '\0';
                fb_backspace();
            }
            continue;
        }

        if (length + 1 < size)
        {
            buffer[length++] = (char)ch;
            buffer[length] = '\0';
            fb_putchar((char)ch);
        }
    }
}
