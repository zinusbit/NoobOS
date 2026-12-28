BITS 32 ; We are switching to protected mode after booting from the disk

; There exists a standard for loading various x86 kernels using a bootloader called Multiboot specification

SECTION .multiboot
align 4
    dd      0x1BADB002          ; This magic number value is used to indentify the header
    dd      0x00                ; Flags
    dd      - (0x1BADB002+0x00) ; Checksum value should be 0 when magic number is added to the flags

SECTION .text


GLOBAL start
EXTERN kernel_main      ; We are declaring kernel_main as an external function

start:
    cli                 ; Clear interrupts

    mov esp, stack_top  
    and esp, 0xfffffff0

    call kernel_main    ; We are calling kernel_main() from the kernel.c file

.hang:
    cli                 ; Clear interrupts
    hlt                 ; Halt execution
    jmp .hang             ; Jump back to end label

SECTION .bss
align 16

stack_bottom:
    resb 16384
stack_top: