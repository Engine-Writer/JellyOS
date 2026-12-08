[section .text]

[bits 32]
global outb
outb:
    mov dx, [esp + 4]
    mov al, [esp + 8]
    out dx, al
    ret

global inb
inb:
    mov dx, [esp + 4]
    xor eax, eax
    in al, dx
    ret

global outw
outw:
    mov dx, [esp + 4]
    mov ax, [esp + 8]
    out dx, ax
    ret

global inw
inw:
    mov dx, [esp + 4]
    xor eax, eax
    in ax, dx
    ret

global outl
outl:
    mov dx,  [esp + 4]
    mov eax, [esp + 8]
    out dx, eax
    ret

global inl
inl:
    mov dx, [esp + 4]
    xor eax, eax
    in eax, dx
    ret


global hcf
hcf:
    cli
    hlt
    jmp hcf

global crash
crash:
    ; div by 0
    mov ecx, 0x1337
    mov eax, 0
    div eax
    ; int 0x80
    ret

global fast_a20_reboot
fast_a20_reboot:
    in al, 0x92
    or al, 1
    out 0x92, al

