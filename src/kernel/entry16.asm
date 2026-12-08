; TODO: REAL PE/COFF HEADER
[bits 16]
[section .entry16]
[global _start]
[global entry16]
[extern entry32]
[global sudoku]
[global mmap_ent]
times 8 dq 0  ; 0x40 PE/COFF skip

_start:
entry16:
    xor di, di
    mov sp, 0x7C00
    mov bp, sp
    mov ss, di

    pusha

    mov si, no_magic
    cmp eax, 0x2BADA559
    jne .badboot

    mov si, success_from_kernel
    call print_si

    mov si, e820_failed
    call map_e820
    jc .badboot

    popa

    cli
    lgdt [GDT_descriptor]
    mov eax, cr0
    or eax, 1
    mov cr0, eax

    jmp CODE_SEG:start_protected_mode
    jmp $

.badboot:
    call print_si
    jmp sudoku

; Yea its the same one from the bios routine
print_si:
    lodsb
    test al, al
    jz .done
    mov ah, 0x0E
    int 0x10
    jmp print_si
.done:
    ret

sudoku:
    cli
.sudoku_loop:
    hlt
    jmp .sudoku_loop

map_e820:
    mov edi, mmap_buf
    shr edi, 4
    mov es, di
    mov edi, mmap_buf
    and di, 15  ; low 4 bits

    xor ebx, ebx  ; EBX = 0 to start E820
    xor si, si    ; SI = entry count

.e820_loop:
    mov edx, 0x534D4150  ; 'SMAP' signature
    mov ecx, 24          ; bytes per entry
    mov eax, 0xE820

    int 0x15  ; BIOS E820h call

    jc .e820_done
    cmp eax, 0x534D4150
    jne .e820_done

    add edi, 24  ; advance offset
    inc si       ; count++

    cmp ebx, 0
    jne .e820_loop

.e820_done:
    mov edi, mmap_ent  ; get linear address
    shr edi, 4         ; segment
    mov es, di         ; FS = mmap_ent >> 4
    mov edi, mmap_ent  ; offset
    and di, 15         ; within segment
    mov es:[di], si    ; store entry count
    xor di, di
    mov es, di

    ret


CODE_SEG equ GDT_code - GDT_start
DATA_SEG equ GDT_data - GDT_start

success_from_kernel  db 13, 10, "As kernel, welcome cro...", 0
e820_failed          db 13, 10, "E820 Memory Mapping Failed :C", 0
no_magic             db 13, 10, "No magic in EAX :C", 0

align 16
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

align 4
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

    call fpu_init
    jmp entry32

fpu_init:
    clts
    mov eax, cr0
    and eax, ~(1 << 2)
    or eax, (1 << 1);
    mov cr0, eax
    mov eax, cr4
    or eax, 3 << 9
    mov cr4, eax
    fninit
    fclex

    ret


align 8
mmap_ent:
    dq 0  ; Entry count (qword)
mmap_buf:
    times (48 * 3) dq 0  ; Buffer for up to 48 entries (1152 bytes)

