; TODO: REAL PE/COFF HEADER
[bits 16]
[section .entry16]
[global _start]
[global entry16]
[extern entry32]
[global sudoku]
times 8 dq 0  ; 0x40 PE/COFF skip

_start:
entry16:
    xor di, di
    mov sp, 0x7C00
    mov bp, sp
    mov ss, di

    pusha

    cmp eax, 0x2BADA559
    jne .badboot

    mov si, successFromKernel

    call printSi
    popa

    ; NOTE: DO SHIT HERE, E.X. GET MEMORY MAP
    ; NOTE: MAKE ANYTHING IN 0x7000 - 0x7A00 AND CHANGE STACK IN C

    cli
    lgdt [GDT_descriptor]
    mov eax, cr0
    or eax, 1
    mov cr0, eax

    jmp CODE_SEG:start_protected_mode
    jmp $

.badboot:
    mov si, noMagic
    call printSi
    jmp sudoku

; Yea its the same one from the bios routine
printSi:
    lodsb
    test al, al
    jz .done
    mov ah, 0x0E
    int 0x10
    jmp printSi
.done:
    ret

sudoku:
    cli
.sudokuLoop:
    hlt
    jmp .sudokuLoop


CODE_SEG equ GDT_code - GDT_start
DATA_SEG equ GDT_data - GDT_start

successFromKernel  db 13, 10, "As kernel, welcome cro...", 0
noMagic            db 13, 10, "No magic in EAX :C", 0


GDT_start:
    GDT_null:
        dd 0x0
        dd 0x0

    GDT_code:
        dw 0xffff
        dw 0x0
        db 0x0
        db 0b10011010
        db 0b11001111
        db 0x0

    GDT_data:
        dw 0xffff
        dw 0x0
        db 0x0
        db 0b10010010
        db 0b11001111
        db 0x0

GDT_end:

GDT_descriptor:
    dw GDT_end - GDT_start - 1
    dd GDT_start


[bits 32]
start_protected_mode:
    mov ax, DATA_SEG
	mov ds, ax
	mov ss, ax
	mov es, ax
	mov fs, ax
	mov gs, ax
	
	mov ebp, 0x90000  ; TODO: POST C++ LOAD CHANGE TS PLEASE GUYS
	mov esp, ebp

    jmp entry32
