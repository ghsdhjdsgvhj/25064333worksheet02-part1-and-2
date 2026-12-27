#!/bin/bash
set -eu

task="${1:-}"

if [ "$task" = "1" ]; then
    nasm -f elf tasks/task1/loader.asm -o tasks/task1/loader.o
    ld -m elf_i386 -T source/link.ld tasks/task1/loader.o -o kernel.elf
    exit 0
fi

if [ "$task" != "2" ] && [ "$task" != "3" ]; then
    if [ "$task" != "31" ] && [ "$task" != "32" ] && [ "$task" != "33" ]; then
        echo "Usage: bash source/build.sh {1|2|3|31|32|33}" >&2
        exit 2
    fi
fi

if [ "$task" = "31" ] || [ "$task" = "32" ] || [ "$task" = "33" ]; then
    part2_task="${task}"
    task="3"
else
    part2_task=""
fi

if [ "$task" != "2" ] && [ "$task" != "3" ]; then
    echo "Usage: bash source/build.sh {1|2|3|31|32|33}" >&2
    exit 2
fi

if [ "$task" = "2" ]; then
    nasm -f elf tasks/task3/loader.asm -o tasks/task2/loader.o
    nasm -f elf tasks/task3/io.s -o tasks/task2/io.o
    kmain_source=tasks/task2/kmain.c
    kmain_object=tasks/task2/kmain.o
else
    nasm -f elf tasks/task3/loader.asm -o tasks/task3/loader.o
    nasm -f elf tasks/task3/io.s -o tasks/task3/io.o
    kmain_source=tasks/task3/kmain.c
    kmain_object=tasks/task3/kmain.o
fi

include_flags=(-Itasks/task1 -Itasks/task2 -Itasks/task3)

gcc -m32 -ffreestanding -fno-builtin -fno-builtin-memcpy \
    -fno-builtin-memset -fno-stack-protector -Wall -Wextra -Werror \
    "${include_flags[@]}" "-DWORKSHEET_TASK=$task" \
    ${part2_task:+-DPART2_TASK="$part2_task"} \
    -c "$kmain_source" \
    -o "$kmain_object"
gcc -m32 -ffreestanding -fno-builtin -fno-builtin-memcpy \
    -fno-builtin-memset -fno-stack-protector -Wall -Wextra -Werror \
    "${include_flags[@]}" -c tasks/task3/framebuffer.c \
    -o tasks/task3/framebuffer.o

if [ "$task" = "2" ]; then
    ld -m elf_i386 -T source/link.ld tasks/task2/loader.o tasks/task2/kmain.o \
        tasks/task2/io.o tasks/task3/framebuffer.o -o kernel.elf
    exit 0
fi

nasm -f elf tasks/task1/interrupt_handlers.s -o tasks/task1/interrupt_handlers.o
nasm -f elf tasks/task1/interrupt_asm.s -o tasks/task1/interrupt_asm.o
nasm -f elf tasks/task3/hardware_interrupt_enabler.s \
    -o tasks/task3/hardware_interrupt_enabler.o

gcc -m32 -ffreestanding -fno-builtin -fno-builtin-memcpy \
    -fno-builtin-memset -fno-stack-protector -Wall -Wextra -Werror \
    "${include_flags[@]}" -c tasks/task1/pic.c -o tasks/task1/pic.o
gcc -m32 -ffreestanding -fno-builtin -fno-builtin-memcpy \
    -fno-builtin-memset -fno-stack-protector -Wall -Wextra -Werror \
    "${include_flags[@]}" -c tasks/task1/keyboard.c -o tasks/task1/keyboard.o
gcc -m32 -ffreestanding -fno-builtin -fno-builtin-memcpy \
    -fno-builtin-memset -fno-stack-protector -Wall -Wextra -Werror \
    "${include_flags[@]}" -c tasks/task1/interrupts.c -o tasks/task1/interrupts.o
gcc -m32 -ffreestanding -fno-builtin -fno-builtin-memcpy \
    -fno-builtin-memset -fno-stack-protector -Wall -Wextra -Werror \
    "${include_flags[@]}" -c tasks/task2/input_buffer.c \
    -o tasks/task2/input_buffer.o
gcc -m32 -ffreestanding -fno-builtin -fno-builtin-memcpy \
    -fno-builtin-memset -fno-stack-protector -Wall -Wextra -Werror \
    "${include_flags[@]}" -c tasks/task3/terminal.c \
    -o tasks/task3/terminal.o

ld -m elf_i386 -T source/link.ld tasks/task3/loader.o \
    tasks/task3/kmain.o tasks/task3/io.o tasks/task3/framebuffer.o \
    tasks/task1/pic.o tasks/task1/keyboard.o tasks/task1/interrupt_handlers.o \
    tasks/task1/interrupt_asm.o tasks/task3/hardware_interrupt_enabler.o \
    tasks/task1/interrupts.o tasks/task2/input_buffer.o tasks/task3/terminal.o \
    -o kernel.elf
