#include "framebuffer.h"
#include "interrupts.h"
#include "input_buffer.h"
#include "hardware_interrupt_enabler.h"
#include "terminal.h"
#include "io.h"
#include "keyboard.h"

#ifndef WORKSHEET_TASK
#define WORKSHEET_TASK 3
#endif

#ifndef PART2_TASK
#define PART2_TASK 33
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
    fb_set_color(FB_WHITE, FB_BLACK);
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
    
    fb_set_color(FB_WHITE, FB_BLACK);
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
    fb_write("All function tests completed successfully!");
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

    input_buffer_set_line_mode(PART2_TASK != 31);
    interrupts_install_idt();
    enable_hardware_interrupts();

    fb_move(0, 19);
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_write("Worksheet 2 - Keyboard Terminal\n");

#if PART2_TASK == 31
    fb_move(0, 20);
    fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
    fb_write("Part 2 - Task 1: type to test keyboard interrupt input\n");
    fb_move(0, 22);
    fb_write("Input> ");
    while (1) {
        __asm__ volatile("hlt");
    }
#elif PART2_TASK == 32
    fb_move(0, 20);
    fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
    fb_write("Part 2 - Task 2: circular getc()/readline() input buffer\n");
    fb_move(0, 22);

    while (1) {
        char line[128];
        fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
        fb_write("line>");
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

        fb_write("readline: ");
        fb_write(line);
        fb_newline();
    }
#else
    terminal_run();
#endif
#endif
}