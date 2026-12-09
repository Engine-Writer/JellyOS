[section .text]
[bits 32]
[extern mmap_ent]

global x86_init
x86_init: ; ([HAL::InitData -> [esp + sizeof]])
    ; Nothing to do.
    ret

global x86_get_processor_info
x86_get_processor_info:
    mov eax, 1 ; { .cpus = 1 }
    ret
