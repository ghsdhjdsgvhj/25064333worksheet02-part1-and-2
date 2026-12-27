#include "framebuffer.h"
#include "io.h"

/* Framebuffer memory address */
#define FB_ADDRESS 0x000B8000

/* The I/O ports */
#define FB_COMMAND_PORT 0x3D4
#define FB_DATA_PORT    0x3D5

/* Minimal libc routines required by the freestanding Clang build */
void *memcpy(void *dest, const void *src, unsigned int count) {
    unsigned char *d = (unsigned char *)dest;
    const unsigned char *s = (const unsigned char *)src;
    for (unsigned int i = 0; i < count; i++) d[i] = s[i];
    return dest;
}

/* The I/O port commands */
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND  15

static char *fb = (char *) FB_ADDRESS;
static unsigned short cursor_x = 0;
static unsigned short cursor_y = 0;
static unsigned char current_fg = FB_WHITE;
static unsigned char current_bg = FB_BLACK;

/** fb_move_cursor:
 *  Moves the cursor of the framebuffer to the given linear position
 */
static void fb_move_cursor(unsigned short pos) {
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT,    ((pos >> 8) & 0x00FF));
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT,    pos & 0x00FF);
}

/** fb_move:
 *  2D API to move cursor to (x, y)
 */
void fb_move(unsigned short x, unsigned short y) {
    if (x >= FB_WIDTH)  x = FB_WIDTH - 1;
    if (y >= FB_HEIGHT) y = FB_HEIGHT - 1;
    cursor_x = x;
    cursor_y = y;
    fb_move_cursor(cursor_y * FB_WIDTH + cursor_x);
}

/** fb_set_color:
 *  Sets the current foreground and background text color
 */
void fb_set_color(unsigned char fg, unsigned char bg) {
    current_fg = fg & 0x0F;
    current_bg = bg & 0x0F;
}

/** fb_write_cell:
 *  Writes a character with foreground and background color at index i
 */
void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg) {
    fb[i * 2]     = c;
    fb[i * 2 + 1] = ((bg & 0x0F) << 4) | (fg & 0x0F);
}

/** fb_clear:
 *  Clears the entire framebuffer and resets cursor to (0, 0)
 */
void fb_clear(void) {
    for (unsigned int i = 0; i < FB_WIDTH * FB_HEIGHT; i++) {
        fb_write_cell(i, ' ', current_fg, current_bg);
    }
    fb_move(0, 0);
}

/** fb_scroll:
 *  Scrolls the screen up by one line if cursor_y reaches FB_HEIGHT
 */
static void fb_scroll(void) {
    if (cursor_y >= FB_HEIGHT) {
        for (unsigned int y = 0; y < FB_HEIGHT - 1; y++) {
            for (unsigned int x = 0; x < FB_WIDTH; x++) {
                unsigned int dst = (y * FB_WIDTH + x) * 2;
                unsigned int src = ((y + 1) * FB_WIDTH + x) * 2;
                fb[dst]     = fb[src];
                fb[dst + 1] = fb[src + 1];
            }
        }
        /* Clear last line */
        for (unsigned int x = 0; x < FB_WIDTH; x++) {
            fb_write_cell((FB_HEIGHT - 1) * FB_WIDTH + x, ' ', current_fg, current_bg);
        }
        cursor_y = FB_HEIGHT - 1;
    }
}

/** fb_putchar:
 *  Writes a single character at the current cursor position
 */
void fb_putchar(char c) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\r') {
        cursor_x = 0;
    } else if (c == '\t') {
        cursor_x = (cursor_x + 4) & ~3;
    } else {
        unsigned int index = cursor_y * FB_WIDTH + cursor_x;
        fb_write_cell(index, c, current_fg, current_bg);
        cursor_x++;
    }

    if (cursor_x >= FB_WIDTH) {
        cursor_x = 0;
        cursor_y++;
    }

    fb_scroll();
    fb_move_cursor(cursor_y * FB_WIDTH + cursor_x);
}

/** fb_write:
 *  Writes a null-terminated string to the framebuffer
 */
void fb_write(const char *buf) {
    for (unsigned int i = 0; buf[i] != '\0'; i++) {
        fb_putchar(buf[i]);
    }
}

void fb_backspace(void) {
    if (cursor_x > 0) {
        cursor_x--;
    } else if (cursor_y > 0) {
        cursor_y--;
        cursor_x = FB_WIDTH - 1;
    } else {
        cursor_x = 0;
    }
    fb_write_cell(cursor_y * FB_WIDTH + cursor_x, ' ', current_fg, current_bg);
    fb_move_cursor(cursor_y * FB_WIDTH + cursor_x);
}

void fb_newline(void) {
    cursor_x = 0;
    cursor_y++;
    fb_scroll();
    fb_move_cursor(cursor_y * FB_WIDTH + cursor_x);
}

/** fb_write_num:
 *  Writes a signed decimal integer to the framebuffer
 */
void fb_write_num(int num) {
    if (num == 0) {
        fb_putchar('0');
        return;
    }
    if (num < 0) {
        fb_putchar('-');
        /* Handle INT_MIN safely */
        unsigned int u = (unsigned int)(-(num + 1)) + 1;
        char buf[12];
        int i = 0;
        while (u > 0) {
            buf[i++] = (u % 10) + '0';
            u /= 10;
        }
        while (--i >= 0) fb_putchar(buf[i]);
        return;
    }

    char buf[12];
    int i = 0;
    while (num > 0) {
        buf[i++] = (num % 10) + '0';
        num /= 10;
    }
    while (--i >= 0) {
        fb_putchar(buf[i]);
    }
}

/** fb_write_hex:
 *  Writes an unsigned 32-bit integer in hexadecimal format
 */
void fb_write_hex(unsigned int num) {
    const char hex_chars[] = "0123456789ABCDEF";
    fb_write("0x");
    for (int i = 28; i >= 0; i -= 4) {
        fb_putchar(hex_chars[(num >> i) & 0xF]);
    }
}