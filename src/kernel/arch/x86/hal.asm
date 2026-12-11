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
    call fpu_init
    ret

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
