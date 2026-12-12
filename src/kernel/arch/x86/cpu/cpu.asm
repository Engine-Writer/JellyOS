[section .text]
[bits 32]

global set_property_x86
set_property_x86:
    mov ecx, [esp + 4] ; MSR index
    mov eax, [esp + 8] ; Value low 32 bits
    mov edx, [esp + 12]; Value high 32 bits
    wrmsr
    ret

global get_property_x86
get_property_x86:
    mov ecx, [esp + 4]
    rdmsr
    ret

; FIXME: FIX THIS CODE CAUSING TRICK EXPLOSION
global cpuid_x86
cpuid_x86:
    push ebx
    push edi

    mov eax, [esp + 12]
    mov ecx, [esp + 16]

    cpuid

    mov edi, [esp + 20]
    mov [edi + 0], eax
    mov [edi + 4], ebx
    mov [edi + 8], ecx
    mov [edi + 12], edx

    pop edi
    pop ebx
    ret

global cpuid_leaf1_x86
cpuid_leaf1_x86:
    mov eax, [esp + 4]
    push ebx ; Save ebx
    cpuid ; Clobbers: eax, ebx, ecx, edx
    mov eax, ecx
    ; edx contains well edx
    pop ebx ; Restore ebx
    ret

global initialize_x86
initialize_x86: ; ([HAL::InitArgs <-- [esp + sizeof]])
    pushad
    call initialize_x87
    popad
    ret

global initialize_x87
initialize_x87:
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

