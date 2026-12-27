# UFCFWK-15-2 — Tiny OS (Worksheet 2)

## Project structure

```text
tasks/task1/                 # Boot loader and Part 2 keyboard interrupt files
tasks/task2/                 # C-function kernel and Part 2 input buffer API
tasks/task3/                 # Kernel, shared drivers, and Part 2 terminal
task4/                      # Documentation and screenshots
source/                     # Shared build script and linker script
iso/boot/grub/              # GRUB menu and boot image
.gitignore
Makefile
README.md
```

The ELF kernel must be copied to `iso/boot/kernel.elf` before the ISO is created.
There are only three task folders. Part 2 Task 1 files are in `tasks/task1/`,
Task 2 input-buffer files are in `tasks/task2/`, and Task 3 terminal files are
in `tasks/task3/`. Shared Part 2 kernel, loader, framebuffer, and I/O files are
also in `tasks/task3/`.

## Task 1 — Minimal Multiboot kernel

The minimal Task 1 loader is the ELF entry point. It writes `0xCAFEBABE` to
`EAX` and loops; the stack and C call are introduced in Task 2.

```asm
; tasks/task1/loader.asm
mov eax, 0xCAFEBABE
.loop:
    jmp .loop
```

The linker script loads the kernel from `0x00100000`, and the GRUB configuration in `iso/boot/grub/menu.lst` selects `/boot/kernel.elf`.

The required GRUB Legacy file `iso/boot/grub/stage2_eltorito` is included in this repository so the ISO can be rebuilt and booted with QEMU.

Build and create the ISO:

```sh
mingw32-make iso-task1
mingw32-make run-task1
```

## Run each worksheet task separately

### Run it from VS Code

Press `Ctrl+Shift+P`, choose **Tasks: Run Task**, then select the matching
entry below. Task 1 has separate build and run entries; use the trace entry to
see `EAX=cafebabe`. Task 4 is documentation, so it has no OS to boot.

| Worksheet task | VS Code task label | Terminal command | What happens |
|---|---|---|---|
| 1 | `Task 1 - Build ISO` | `mingw32-make iso-task1` | Builds the minimal kernel and ISO. |
| 1 | `Task 1 - Boot with CPU trace` | `mingw32-make run-task1-trace` | Boots the minimal kernel; stop with `Ctrl+C`, then inspect `logQ.txt`. |
| 2 | `Task 2 - Run C function tests` | `mingw32-make run-task2` | Prints the three C function results, then halts. |
| 3 | `Task 3 - Run framebuffer demo` | `mingw32-make run-task3` | Runs the framebuffer demo and keyboard terminal. |
| 4 | `Task 4 - Documentation checklist` | `mingw32-make task4` | Documentation only; add the ISO, framebuffer, and Task 3 API-test screenshots. |

### Which files belong to each task?

| Task | Main files to open | Purpose |
|---|---|---|
| 1 | `tasks/task1/loader.asm`, `source/link.ld`, `iso/boot/grub/menu.lst` | Minimal boot entry, linker placement, and GRUB kernel selection. |
| 2 | `tasks/task2/kmain.c`, `tasks/task3/loader.asm`, `tasks/task3/framebuffer.c`, `tasks/task3/io.s` | Uses the shared loader and framebuffer/I/O sources, then tests the C functions. |
| 3 | `tasks/task3/loader.asm`, `tasks/task3/kmain.c`, `tasks/task1/`, `tasks/task2/`, `tasks/task3/` | Framebuffer demonstration and keyboard terminal/interrupt support. |
| 4 | `task4/README.md`, `task4/screenshots/iso-build.png`, `task4/screenshots/framebuffer-qemu.png`, `task4/screenshots/framebuffer-api-test.png` | Explains the implementation and provides evidence with the QEMU boot, Task 2, and Task 3 screenshot. |

`Makefile` and `source/build.sh` select and build the Task 1, 2, or 3 kernel.
`source/link.ld` and the GRUB files are shared build/boot support.
The default `mingw32-make all` build is Task 3; use the task-specific commands
above when asked to demonstrate one task only.

### Run from a terminal

In PowerShell, first go to the project folder. Run a Make target through
`mingw32-make.exe` (do not enter `run-task2` by itself):

```powershell
Set-Location 'C:\Users\ACER\Downloads\worksheet2'
& 'C:\msys64\mingw32\bin\mingw32-make.exe' run-task2
```

For the other targets, replace `run-task2` with `run-task1`, `run-task1-trace`,
`run-task3`, or `task4`. Run one target at a time. The Makefile builds the
kernel in WSL; do not run `bash source/build.sh` directly from Windows, because
the Windows MinGW linker does not support the required `elf_i386` format.

Each task build overwrites `kernel.elf`, `iso/boot/kernel.elf`, and `os.iso`
with that task's image. Build/run one task at a time.

Trace CPU register writes:

```powershell
& 'C:\msys64\mingw32\bin\mingw32-make.exe' run-trace
```

The kernel loop means the trace is intentionally stopped with `Ctrl+C`. Check `logQ.txt` for `0xCAFEBABE`.

## Task 2 — Calling C from assembly

The loader establishes the stack before calling `kmain`, which is the C entry point.

```asm
extern kmain
call kmain
```

The kernel tests:

- `sum_of_three(10, 20, 30)` → `60`
- `factorial(5)` → `120`
- `multiply_and_add(4, 5, 6)` → `26`

## Task 3 — Framebuffer API

The driver uses memory-mapped framebuffer address `0x000B8000` and I/O ports `0x3D4`/`0x3D5` to control the VGA cursor.

Key API operations are:

```c
void fb_move(unsigned short x, unsigned short y);
void fb_set_color(unsigned char fg, unsigned char bg);
void fb_clear(void);
void fb_write(const char *buf);
void fb_write_num(int num);
void fb_write_hex(unsigned int num);
```

The kernel demonstrates cursor positioning, text/background colours, decimal output, hexadecimal output and clearing/moving the cursor.

Run the graphical terminal:

```sh
mingw32-make run
```

Run in Curses mode (keyboard input is controlled through Telnet):

```sh
mingw32-make run-curses
```

In a second terminal:

```sh
telnet localhost 45454
quit
```

## Task 4 — Documentation and screenshots

### Implementation notes and verification

The loader provides the Multiboot header and a 4 KB stack before calling
`kmain`. The linker script places the kernel at `0x00100000`, and the GRUB
menu loads `/boot/kernel.elf`. The Task 2 functions are called from `kmain`
and their results are printed through the framebuffer:

```text
sum_of_three(10, 20, 30)  = 60
factorial(5)              = 120
multiply_and_add(4, 5, 6) = 26
```

The framebuffer driver writes character/attribute pairs to VGA memory at
`0x000B8000`; it uses ports `0x3D4` and `0x3D5` to update the hardware cursor.
Its public API supports 2D cursor positioning, foreground/background colours,
clearing, and text, decimal, and hexadecimal output. The kernel exercises
these operations before enabling the keyboard terminal.

The following build commands completed successfully in this workspace:

```text
mingw32-make all
mingw32-make iso
```

The generated `kernel.elf` and `os.iso` are present. The existing QEMU CPU
trace in `logQ.txt` contains the required register value:

```text
EAX=cafebabe EBX=000322a0 ECX=00000000 EDX=00000001
```

The kernel's framebuffer demonstration displays:

1. A title banner in light cyan.
2. Task 2 decimal results for the C functions.
3. `0xCAFEBABE` in the hexadecimal output test.
4. A highlighted 2D cursor-position demo at `(10, 14)`.
5. The `myos>` terminal prompt after interrupt setup.

The additional framebuffer API screenshot also verifies character output,
string output, decimal and hexadecimal numbers, cursor positioning,
text/blue attributes, and clearing the screen. The screenshot records
`All Framebuffer tests completed!` after the tests finish.

### Required screenshots

![QEMU booting the kernel from the ISO](task4/screenshots/iso-build.png)

![Task 2 C function test results in QEMU](task4/screenshots/framebuffer-qemu.png)

![Worksheet 2 Part 1 - Task 3 framebuffer API test results](task4/screenshots/framebuffer-api-test.png)

The repository also needs to be pushed to the required GitHub repository and
its URL included in the submission. No GitHub remote is configured in this
checkout.

## Clean and rebuild

```sh
mingw32-make clean
mingw32-make iso
```

Part 2 files are grouped into the existing `tasks/task1/`, `tasks/task2/`, and `tasks/task3/` folders; shared kernel and device support lives in `tasks/task3/`. Task 4 documentation is in `task4/`, and build support remains in `source/`.

## Worksheet 2, Part 2 — Interrupts, input and terminal

### Interrupt setup

The keyboard IRQ is IRQ1, remapped to interrupt vector 33. `interrupts_install_idt()`:

1. Initializes all 256 IDT descriptors.
2. Installs `interrupt_handler_33` for vector 33.
3. Loads the IDT with `lidt`.
4. Remaps the PIC from offsets `0x20/0x28` to `0x20/0x28`.
5. Unmasks IRQ1 on the master PIC.
After IDT/PIC setup returns, `kmain()` enables interrupts with `sti`.

```asm
no_error_code_interrupt_handler 33
```

The assembly wrapper saves the registers, passes interrupt number 33 to the C handler,
restores the registers, removes the two pushed values, and executes `iret`.

### Implemented drivers

- `tasks/task3/io.s` / `io.h`: port input/output functions.
- `tasks/task3/types.h`: shared integer typedefs.
- `tasks/task3/framebuffer.c`: text display, backspace, and newline operations.
- `tasks/task3/hardware_interrupt_enabler.s`: `sti` / `cli` wrappers.
- `tasks/task1/`: IDT setup, keyboard IRQ handling, scan-code conversion, and PIC support.
- `tasks/task2/input_buffer.c` / `input_buffer.h`: circular buffer, `getc()`, and `readline()`.
- `tasks/task3/terminal.c` / `terminal.h`: command table and terminal command loop.

### Input API

- `getc()` removes one character from the circular input buffer. It returns `-1` when no input is available and `INPUT_BUFFER_OVERFLOW` when queued input has overflowed.
- `input_buffer_put()` returns `1` when it queues an event and `0` when overflow handling drops it.
- `readline()` reads through `getc()` until Enter, safely leaves one byte for `'\0'`, and ignores characters that do not fit in the supplied buffer.
- `readline()` echoes only accepted characters; Backspace updates both the returned string and framebuffer. In line mode, the interrupt handler queues input and `readline()` owns the echo.
- If the 256-byte queue fills, queued input is discarded and the rest of that line is ignored through Enter. `readline()` then returns `INPUT_BUFFER_OVERFLOW`, so the caller can report the discarded line.
- Queue access is protected with interrupts disabled. Before `readline()` halts for input, it checks the queue atomically and uses `sti; hlt` to avoid a lost keyboard wakeup.

```c
int getc(void);
int readline(char *buffer, u32int size);
```

Keyboard input is stored in a 256-byte circular buffer. When it fills, the
implementation does not overwrite older input: it discards the affected line,
reports the overflow, and resumes accepting input after Enter.

### Terminal

The kernel installs the IDT, unmasks keyboard IRQ1, enables interrupts, and displays `myos>` at the terminal. Available commands are:

- `help`
- `echo [text]`
- `clear`
- `version`
- `shutdown`

Unknown commands produce an error message. Backspace edits the current line and Enter submits it.

Commands are stored in a table:

```c
struct command {
    const char *name;
    void (*function)(char *args);
};
```

The terminal first separates the command from its arguments at the first space,
looks up the command in the table, and calls the matching handler.

### Running Part 2

Part 2 can be demonstrated as three separate tasks:

| Task | Purpose | Command |
|---|---|---|
| 1 | Keyboard interrupt and screen input | `mingw32-make run-part2-task1` |
| 2 | Circular input buffer with `getc()`/`readline()` | `mingw32-make run-part2-task2` |
| 3 | Command terminal | `mingw32-make run-part2-task3` |

Each command rebuilds a separate kernel variant with `PART2_TASK=31`,
`PART2_TASK=32`, or `PART2_TASK=33`.

```powershell
& 'C:\msys64\mingw32\bin\mingw32-make.exe' run-part2-task1
```

For Curses mode:

```powershell
& 'C:\msys64\mingw32\bin\mingw32-make.exe' run-part2-curses
```

In a second terminal:

```text
telnet localhost 45454
quit
```

### Part 2 screenshot

#### Part 2 - Task 1: Keyboard interrupt input

![Keyboard input handled by the Part 2 Task 1 interrupt](task4/screenshots/part2-task1-keyboard.png)

#### Part 2 - Task 2: Circular input buffer and readline

![Task 2 getline and readline input-buffer demonstration](task4/screenshots/part2-task2-readline.png)

#### Part 2 - Task 3: Terminal commands

![Worksheet 2 Part 2 terminal with keyboard interrupt commands](task4/screenshots/part2-terminal.png)

## Worksheet coverage checklist

### Part 1 requirements

- [x] Repository contains a Multiboot assembly loader that writes `0xCAFEBABE`
  to `EAX` and loops.
- [x] `source/link.ld` places the kernel at `0x00100000`.
- [x] GRUB Legacy loads `iso/boot/kernel.elf` through
  `iso/boot/grub/menu.lst`.
- [x] The Make targets assemble, link, copy the ELF into the ISO structure,
  create `os.iso`, and run or trace it with QEMU.
- [x] Assembly transfers control to `kmain()` and the C tests call
  `sum_of_three()`, `factorial()`, and `multiply_and_add()`.
- [x] The framebuffer driver exposes 2D positioning, text, decimal and
  hexadecimal output, foreground/background colours, backspace/newline, and
  clearing.
- [ ] A final GitHub URL must be added here after pushing the completed
  repository to the SCCT organisation.

### Part 2 requirements

- [x] `inb()` reads an I/O port and `outb()` writes an I/O port.
- [x] Shared integer types are defined in `tasks/task3/types.h`.
- [x] PIC remapping, IRQ acknowledgment, and master-PIC IRQ1 unmasking are
  implemented.
- [x] A 256-entry IDT is initialized and keyboard interrupt vector 33 is
  installed.
- [x] Assembly interrupt wrappers save registers, call the C handler, restore
  registers, and execute `iret`.
- [x] Keyboard press codes are converted to ASCII; releases and unknown codes
  are ignored.
- [x] Backspace, Enter, regular characters, and the framebuffer cursor are
  handled.
- [x] `getc()` returns one buffered character or `-1` when empty.
- [x] `readline()` uses `getc()`, preserves a null terminator, limits input to
  the supplied size, handles overflow, and returns on Enter.
- [x] The terminal displays `myos>`, parses command and arguments, dispatches
  commands through a command table, and reports unknown commands.
- [x] The terminal provides `help`, `echo`, `clear`, `version`, and `shutdown`.

## Prerequisites

The build environment used by this repository is Windows with WSL/Ubuntu plus:

- NASM
- GNU `gcc` with 32-bit freestanding support
- GNU `ld` with `elf_i386`
- `genisoimage`
- QEMU for 32-bit x86
- MinGW `mingw32-make`

The main make targets used for submission are:

```powershell
mingw32-make.exe iso-task1
mingw32-make.exe run-task1-trace
mingw32-make.exe run-task2
mingw32-make.exe run-task3
mingw32-make.exe run-part2-task1
mingw32-make.exe run-part2-task2
mingw32-make.exe run-part2-task3
```

To keep one task image in place, build and run only one task at a time.
The build overwrites `kernel.elf`, `iso/boot/kernel.elf`, and `os.iso`.

## Verification and evidence

The worksheet evidence is stored in [task4/screenshots/](/C:/Users/ACER/Downloads/worksheet2/task4/screenshots):

| Evidence | Screenshot |
|---|---|
| GRUB/QEMU boot | [iso-build.png](/C:/Users/ACER/Downloads/worksheet2/task4/screenshots/iso-build.png) |
| C function tests | [framebuffer-qemu.png](/C:/Users/ACER/Downloads/worksheet2/task4/screenshots/framebuffer-qemu.png) |
| Framebuffer API tests | [framebuffer-api-test.png](/C:/Users/ACER/Downloads/worksheet2/task4/screenshots/framebuffer-api-test.png) |
| Interrupt vector setup | [interrupt-number.png](/C:/Users/ACER/Downloads/worksheet2/task4/screenshots/interrupt-number.png) |
| Keyboard IRQ output | [part2-task1-keyboard.png](/C:/Users/ACER/Downloads/worksheet2/task4/screenshots/part2-task1-keyboard.png) |
| Circular buffer and `readline()` | [part2-task2-readline.png](/C:/Users/ACER/Downloads/worksheet2/task4/screenshots/part2-task2-readline.png) |
| Terminal commands | [part2-terminal.png](/C:/Users/ACER/Downloads/worksheet2/task4/screenshots/part2-terminal.png) |

For the Task 1 CPU trace, press `Ctrl+C` after QEMU starts, then verify
`logQ.txt` contains `EAX=cafebabe`. No source code file should be copied into
this README; the implementation and source snippets are documented here only
as evidence of understanding.

## GitHub submission

Before submission:

1. Commit the implementation, documentation, build scripts, and screenshots.
2. Push the repository to the required GitHub organisation.
3. Replace the placeholder text below with the actual repository URL.
4. Include the GitHub URL only in the submission field required by Blackboard.
5. Confirm that the repository is visible and that `README.md` is at the
   repository root.

**GitHub repository:** _Not yet configured_
