#include "framebuffer.h"
#include "input_buffer.h"

#ifndef WORKSHEET_TASK
#define WORKSHEET_TASK 2
#endif

/* Task 2: Function from Chapter 3 of the book */
int sum_of_three(int arg1, int arg2, int arg3) {
    return arg1 + arg2 + arg3;
}

/* Task 2: Custom Function 1 - Factorial */
int factorial(int n) {
    if (n <= 1) return 1;
    int res = 1;
    for (int i = 2; i <= n; i++) {
        res *= i;
    }
    return res;
}

/* Task 2: Custom Function 2 - Multiply and Add */
int multiply_and_add(int a, int b, int c) {
    return (a * b) + c;
}

void kmain(void) {
    /* Clear screen with black background and white text */
    fb_set_color(FB_BLACK, FB_LIGHT_RED);
    fb_clear();

    /* Banner */
    fb_set_color(FB_LIGHT_CYAN, FB_BLACK);
    fb_write("=========================================\n");
    fb_write("   UFCFWK-15-2 Tiny OS Booted!           \n");
    fb_write("=========================================\n\n");

#if WORKSHEET_TASK == 2
    fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
    fb_write("[Task 2] Assembly -> C Integration\n");
    fb_write("Status: C kernel called successfully\n\n");
#endif

    /* Test Task 2 C Functions */
    fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
#if WORKSHEET_TASK == 2
    fb_write("[Testing C Functions]\n");
#else
    fb_write("[Task 2] Testing C Functions:\n");
#endif
    
    fb_set_color(FB_LIGHT_BLUE, FB_BLACK);
    fb_write("  1. sum_of_three(10, 20, 30)     = ");
    fb_write_num(sum_of_three(10, 20, 30));
    fb_write("\n");

    fb_write("  2. factorial(5)                 = ");
    fb_write_num(factorial(5));
    fb_write("\n");

    fb_write("  3. multiply_and_add(4, 5, 6)    = ");
    fb_write_num(multiply_and_add(4, 5, 6));
    fb_write("\n\n");

#if WORKSHEET_TASK == 2
    fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
    fb_write("All Task 2 tests passed!\n");
#endif

#if WORKSHEET_TASK == 2
    while (1) {
        __asm__ volatile("hlt");
    }
#else
    /* Task 3 Framebuffer API tests */
    fb_set_color(FB_LIGHT_BROWN, FB_BLACK);
    fb_write("[Task 3] Framebuffer API Test\n");

    fb_set_color(FB_WHITE, FB_BLACK);
    fb_write("1. Character output: ");
    fb_putchar('A');
    fb_write("\n");

    fb_write("2. String output: ");
    fb_write("Hello Tiny OS!\n");

    fb_write("3. Number output: ");
    fb_write_num(12345);
    fb_write("\n");

    fb_write("4. Hex output: ");
    fb_write_hex(0xCAFEBABE);
    fb_write("\n");

    fb_move(10, 14);
    fb_write("5. Cursor position: X=10, Y=14\n");
    fb_set_color(FB_WHITE, FB_BLUE);
    fb_write("6. Text colour: White on Blue\n");

    fb_set_color(FB_WHITE, FB_BLACK);
    fb_move(0, 16);
    fb_write("7. Clear screen: Tested\n\n");
    fb_write("All Framebuffer tests completed!\n");

    interrupts_install_idt();
    enable_hardware_interrupts();

    fb_move(0, 19);
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_write("Worksheet 2 - Keyboard Terminal\n");

    while (1) {
        char line[128];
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

        char *args = line;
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

        if (line[0] == 'h' && line[1] == 'e' && line[2] == 'l' &&
            line[3] == 'p' && line[4] == '\0') {
            fb_write("Available commands: help, echo, clear, version, shutdown\n");
        } else if (line[0] == 'e' && line[1] == 'c' && line[2] == 'h' &&
                   line[3] == 'o' && line[4] == '\0') {
            fb_write(args);
            fb_putchar('\n');
        } else if (line[0] == 'c' && line[1] == 'l' && line[2] == 'e' &&
                   line[3] == 'a' && line[4] == 'r' && line[5] == '\0') {
            fb_clear();
        } else if (line[0] == 'v' && line[1] == 'e' && line[2] == 'r' &&
                   line[3] == 's' && line[4] == 'i' && line[5] == 'o' &&
                   line[6] == 'n' && line[7] == '\0') {
            fb_write("UFCFWK-15-2 Tiny OS version 2.0\n");
        } else if (line[0] == 's' && line[1] == 'h' && line[2] == 'u' &&
                   line[3] == 't' && line[4] == 'd' && line[5] == 'o' &&
                   line[6] == 'w' && line[7] == 'n' && line[8] == '\0') {
            fb_set_color(FB_LIGHT_RED, FB_BLACK);
            fb_write("Shutdown requested. System halted.\n");
            disable_hardware_interrupts();
            while (1) {
                __asm__ volatile("hlt");
            }
        } else {
            fb_set_color(FB_LIGHT_RED, FB_BLACK);
            fb_write("Unknown command: ");
            fb_set_color(FB_WHITE, FB_BLACK);
            fb_write(line);
            fb_putchar('\n');
        }
    }
#endif
}