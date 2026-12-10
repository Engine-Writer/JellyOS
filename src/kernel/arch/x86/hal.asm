[section .text]
[bits 32]

global x86_cpuid_leaf1
x86_cpuid_leaf1:
    mov eax, [esp + 4]
    push ebx ; Save ebx
    cpuid ; Clobbers: eax, ebx, ecx, edx
    mov eax, ecx
    ; edx contains well edx
    pop ebx ; Restore ebx
    ret

global x86_init
x86_init: ; ([HAL::InitArgs <-- [esp + sizeof]])
    ; Nothing.
    ret
