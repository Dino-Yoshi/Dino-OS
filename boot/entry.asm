section .multiboot align=4
magic: dd 0x1BADB002
flags: dd 0x00000003
checksum: dd -(0x1BADB002 + 0x0000003)

section .bss align=16
stack_bot: resb 16384
stack_top: 

section .text
global _start
extern kernel_main
_start:
cli
cld
mov esp,stack_top

; passing multiboot info 
sub esp, 8 ; stack align
push ebx ; info ptr
push eax ; multiboot sig
call kernel_main

halt_loop:
    hlt
    jmp halt_loop


