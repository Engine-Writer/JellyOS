[section .text]

[bits 32]
global outb_x86
outb_x86:
    mov dx, [esp + 4]
    mov al, [esp + 8]
    out dx, al
    ret

global inb_x86
inb_x86:
    mov dx, [esp + 4]
    xor eax, eax
    in al, dx
    ret

global outw_x86
outw_x86:
    mov dx, [esp + 4]
    mov ax, [esp + 8]
    out dx, ax
    ret

global inw_x86
inw_x86:
    mov dx, [esp + 4]
    xor eax, eax
    in ax, dx
    ret

global outl_x86
outl_x86:
    mov dx,  [esp + 4]
    mov eax, [esp + 8]
    out dx, eax
    ret

global inl_x86
inl_x86:
    mov dx, [esp + 4]
    xor eax, eax
    in eax, dx
    ret

