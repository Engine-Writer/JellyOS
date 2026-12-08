[bits 32]
[global entry32]
[extern kmain]
[extern sudoku]

entry32:
    sub esp, 12   ; Align esp to 16 bytes (required by SYSV-CCONV)

    push esi      ; arg0 = struct ZeroPage32
    call kmain    ; (call) i32 kmain(ZeroPage32)
    add esp, 16   ;

    jmp sudoku    ;
