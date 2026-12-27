#ifndef INCLUDE_FRAMEBUFFER_H
#define INCLUDE_FRAMEBUFFER_H

/* Framebuffer dimensions */
#define FB_WIDTH  80
#define FB_HEIGHT 25

/* VGA Colors */
#define FB_BLACK         0
#define FB_BLUE          1
#define FB_GREEN         2
#define FB_CYAN          3
#define FB_RED           4
#define FB_MAGENTA       5
#define FB_BROWN         6
#define FB_LIGHT_GREY    7
#define FB_DARK_GREY     8
#define FB_LIGHT_BLUE    9
#define FB_LIGHT_GREEN   10
#define FB_LIGHT_CYAN    11
#define FB_LIGHT_RED     12
#define FB_LIGHT_MAGENTA 13
#define FB_LIGHT_BROWN   14
#define FB_WHITE         15

/* Cursor & Color Configuration */
void fb_move(unsigned short x, unsigned short y);
void fb_set_color(unsigned char fg, unsigned char bg);
void fb_clear(void);

/* Output API */
void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg);
void fb_putchar(char c);
void fb_write(const char *buf);
void fb_write_num(int num);
void fb_write_hex(unsigned int num);
void fb_backspace(void);
void fb_newline(void);

#endif /* INCLUDE_FRAMEBUFFER_H */