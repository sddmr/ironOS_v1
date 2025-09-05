; Multiboot2 header + tiny start for IronOS (i386)
; assemble with: nasm -felf32 boot.s -o boot.o

%define ALIGN  1
%define MEMINFO 1
%define FLAGS  (ALIGN | MEMINFO)
%define MAGIC  0xE85250D6
%define ARCH   0
%define LENGTH header_end - header_start
%define CHECKSUM -(MAGIC + ARCH + LENGTH)

section .multiboot
align 8
header_start:
    dd MAGIC               ; magic
    dd ARCH                ; architecture (i386)
    dd LENGTH              ; header length
    dd CHECKSUM            ; checksum

    ; end tag
    dw 0
    dw 0
    dd 8
header_end:

section .text
global _start
extern kernel_main

_start:
    cli
    mov esp, stack_top
    push eax                ; multiboot magic
    push ebx                ; multiboot info pointer
    call kernel_main
.hang:
    hlt
    jmp .hang

section .bss
align 16
resb 16384
stack_top:
