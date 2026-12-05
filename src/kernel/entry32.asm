[bits 32]
[global entry32]
[extern kmain]
[extern sudoku]

entry32:
    sub esp, 12
    push esi    ; Zero page
    call kmain
    add esp, 16

    jmp sudoku
