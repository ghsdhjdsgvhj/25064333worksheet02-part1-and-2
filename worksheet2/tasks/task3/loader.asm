global loader                   ; the entry symbol for ELF
extern kmain                    ; C entry function

MAGIC_NUMBER equ 0x1BADB002     ; define the magic number constant
FLAGS        equ 0x0            ; multiboot flags
CHECKSUM     equ -MAGIC_NUMBER  ; calculate the checksum (magic + checksum + flags = 0)
KERNEL_STACK_SIZE equ 4096      ; size of stack in bytes (4 KB)

section .bss
align 4                         ; align at 4 bytes
kernel_stack:                   ; label points to beginning of memory
    resb KERNEL_STACK_SIZE      ; reserve stack for the kernel

section .text
align 4                         ; the code must be 4 byte aligned
    dd MAGIC_NUMBER             ; write the magic number to the machine code
    dd FLAGS                    ; the flags
    dd CHECKSUM                 ; and the checksum

loader:                         ; the loader label (defined as entry point in linker script)
    mov esp, kernel_stack + KERNEL_STACK_SIZE   ; point esp to the start of the stack (end of memory area)
    
    mov eax, 0xCAFEBABE         ; Task 1 requirement: place 0xCAFEBABE in eax
    
    call kmain                  ; Task 2 & 3: transfer control to C kernel

.loop:
    jmp .loop                   ; loop forever after kmain returns