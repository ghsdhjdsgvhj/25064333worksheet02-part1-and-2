#include "terminal.h"
#include "interrupts.h"
#include "input_buffer.h"
#include "framebuffer.h"
#include "hardware_interrupt_enabler.h"

struct command {
    const char *name;
    void (*function)(char *args);
};

static int string_equal(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        if (*a != *b)

    
            return 0;
        a++;
        b++;
    }
    return *a == *b;
}

static void command_help(char *args)
{
    (void)args;
    fb_write("Available commands: help, echo, clear, version, shutdown\n");
}

static void command_echo(char *args)
{
    fb_write(args);
    fb_putchar('\n');
}

static void command_clear(char *args)
{
    (void)args;
    fb_clear();
}

static void command_version(char *args)
{
    (void)args;
    fb_write("UFCFWK-15-2 Tiny OS version 2.0\n");
}

static void command_shutdown(char *args)
{
    (void)args;
    fb_set_color(FB_LIGHT_RED, FB_BLACK);
    fb_write("Shutdown requested. System halted.\n");
    disable_hardware_interrupts();
    while (1)
        __asm__ volatile("hlt");
}

static const struct command commands[] = {
    {"help", command_help},
    {"echo", command_echo},
    {"clear", command_clear},
    {"version", command_version},
    {"shutdown", command_shutdown}
};

static void execute_line(char *line)
{
    char *args = line;
    unsigned int i;

    while (*args != ' ' && *args != '\0')
        args++;
    if (*args == ' ') {
        *args = '\0';
        args++;
        while (*args == ' ')
            args++;
    } else {
        args = (char *)"";
    }

    for (i = 0; i < sizeof(commands) / sizeof(commands[0]); i++) {
        if (string_equal(line, commands[i].name)) {
            commands[i].function(args);
            return;
        }
    }

    fb_set_color(FB_LIGHT_RED, FB_BLACK);
    fb_write("Unknown command: ");
    fb_set_color(FB_WHITE, FB_BLACK);
    fb_write(line);
    fb_putchar('\n');
}

void terminal_run(void)
{
    char line[128];

    while (1) {
        fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
        fb_write("myos>");
        fb_set_color(FB_WHITE, FB_BLACK);

        int result = readline(line, sizeof(line));
        if (result == INPUT_BUFFER_OVERFLOW) {
            fb_set_color(FB_LIGHT_RED, FB_BLACK);
            fb_write("Input overflow; line discarded.\n");
            fb_set_color(FB_WHITE, FB_BLACK);
            continue;
        }
        if (result < 0)
            continue;
        if (line[0] == '\0')
            continue;

        execute_line(line);
    }
}
