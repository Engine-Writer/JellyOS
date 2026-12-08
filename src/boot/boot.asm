%ifdef DEBUG
    %ifndef DEBUG_ELF
        %ifdef DEBUG_MAP
            [map all DEBUG_MAP]
        %endif

        [list +]
    %endif
%endif

%ifdef DEBUG_ELF
    [section .bios0 progbits alloc exec nowrite]
%else
    [org 0x7C00]
%endif

[bits 16]

_start:
jmp bootloaderStart  ; useless rn... but looks nice

LOG_STD_SECTSIZE  equ 9
STD_SECTSIZE      equ (1 << LOG_STD_SECTSIZE)

KERNEL_ORIGIN      equ 0x7C00                ; BIOS loads bootloader here
KERNEL_LOAD_ADDR   equ 0x7E00                ; This was for GPT but we aint using it here. kept
SECTOR_COUNT_MIN   equ 0x8                   ; Minimum sectors to read (8)
SECTOR_COUNT_PAD   equ (SECTOR_COUNT_MIN  + 3) / 4  ; IGNORE
SECTOR_COUNT_READ  equ (SECTOR_COUNT_PAD  * 4)  ; SCount Min Aligned up to 4
SECTOR_COUNT_BYTES equ (SECTOR_COUNT_READ * STD_SECTSIZE)

SECTOR16_CHUNKS      equ 0x10       ; DO NOT SET TOO HIGH. CURRENTLY SOMEWHAT MAXIMAL. UPPER LIMIT IS 31 (0x19)
UPPER_READ_LIMIT     equ 0x4000     ; variable, but must be less than 0xF800
UPPER_FILESIZE_LIMIT equ 0xA0000    ; SOMEWHAT CONSTANT to avoid EBDA
SETUP_LOAD_ADDRESS   equ 0xF800     ; Address to load the initos.bin file at (segment MUST be 0x0000)

POST_SECT            equ 0

; ----------------------------
; Entry Point
; ----------------------------
bootloaderStart:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00

    mov [BOOT_DRIVE], dl

    ; ----------------------------
    ; Properly store boot information
    ; ----------------------------
    mov si, modificationOffset1
    mov di, 0x6800
    mov cx, 32
    rep movsb

    ; ----------------------------
    ; Detect Boot Device Type
    ; ----------------------------
    mov si, deviceTypeStrings
    mov al, dl

    cmp al, 0x80
    jb .floppyDevice
    cmp al, 0x90
    jb .hardDiskDevice
    cmp al, 0xF0
    jb .cdromDevice
    jmp .unknownDevice

.hardDiskDevice:
    add si, 4
.floppyDevice:
    jmp .printDeviceType
.cdromDevice:
    add si, 8
    ; DARK MAGIC INCOMING

    mov eax, [modificationOffset2+4]
    shrd [modificationOffset2], eax, 2     ; shift low 32 bits, pull in top 2 bits from EAX
    shr dword [modificationOffset2+4], 2   ; shift high 32 bits
    shr word [diskAddressPacket+2], 2      ; shift size 16* bits
    
    jmp .printDeviceType
.unknownDevice:
    jmp haltSystem

.printDeviceType:
    call printString
    mov si, msgCommonPrefix
    call printString
    call printHexDl

    ; Attempt LBA
    mov dl, [BOOT_DRIVE]
    mov ah, 0x41
    mov bx, 0x55AA
    int 0x13
    jc lbaNotSupported
    cmp bx, 0xAA55
    jne lbaNotSupported
    test cx, 1
    jz lbaNotSupported

    mov cx, 5
.lbaRetryLoop:
    pusha
    mov si, diskAddressPacket
    mov bx, si
    mov ah, 0x42
    int 0x13
    jnc kernelBoot
    popa
    loop .lbaRetryLoop

    mov si, errMsgLba
    jmp bootFailure

lbaNotSupported:
    mov cx, 5
    mov si, POST_SECT
    add si, [modificationOffset2]

.chsRetryLoop:  ; Fallback
    pusha
    mov dl, [BOOT_DRIVE]
    xor ah, ah
    int 0x13
    jc .chsFailHandler

    call convertLbaToChs

    mov dl, [BOOT_DRIVE]
    xor ax, ax
    mov es, ax
    mov bx, KERNEL_LOAD_ADDR
    mov ah, 0x02
    mov al, 2
    int 0x13
    jnc kernelBoot

.chsFailHandler:
    popa
    loop .chsRetryLoop

    mov si, errMsgChs
    jmp bootFailure

kernelBoot:
    mov [BOOT_DRIVE], dl
    popa
    mov si, msgBooting
    call printString
    jmp postboot

bootFailure:
    mov [ERRDATA], ah
    call printString
    mov si, msgCommonPrefix
    call printString
    mov dl, [ERRDATA]
    call printHexDl
    jmp haltSystem

printString:
.nextChar:
    lodsb
    test al, al
    jz .donePrint
    mov ah, 0x0E
    int 0x10
    jmp .nextChar
.donePrint:
    ret

printHexDl:
    mov al, dl
    shr al, 4
    call .printNibble
    mov al, dl
    and al, 0x0F
.printNibble:
    add al, '0'
    cmp al, '9'
    jbe .printDigit
    add al, 7
.printDigit:
    mov ah, 0x0E
    int 0x10
    ret

; ----------------------------
; Halt System on Fatal Error
; ----------------------------
haltSystem:
    cli
.haltLoop:
    hlt
    jmp .haltLoop

; ----------------------------
; Globals and Data
; ----------------------------

msgBooting             db 13, 10, 'BOOTING...', 0
errMsgLba             db 13, 10, 'ERR: LBA', 0
errMsgChs             db 13, 10, 'ERR: CHS', 0
deviceTypeStrings     db 'FDD', 0, 'HDD', 0, 'CDROM', 0, 'OTHER', 0

; ----------------------------
; Convert LBA to CHS
; Uses BIOS INT 13h AH=08h if available, else defaults to 18 sectors, 2 heads
; Returns CHS in CX, DX registers
; ----------------------------
convertLbaToChs:
    push ax
    pusha
    mov ah, 0x08
    mov dl, [BOOT_DRIVE]
    int 0x13
    jc .fallbackChsConversion

    and cl, 0x3F                   ; sectors per track (mask sector bits)
    mov [SECTORS_PER_TRACK], cl
    inc dh                        ; heads count (dh + 1)
    mov [HEADS_PER_CYLINDER], dh
    jmp .chsConversionContinue

.fallbackChsConversion:
    mov byte [SECTORS_PER_TRACK], 18
    mov byte [HEADS_PER_CYLINDER], 2

.chsConversionContinue:
    popa
    mov ax, si                    ; LBA value passed in SI
    xor dx, dx
    div word [SECTORS_PER_TRACK]  ; ax = LBA / sectors per track, dl = LBA % sectors
    mov cl, dl
    inc cl                        ; sector = (LBA % sectors per track) + 1

    xor dx, dx
    div word [HEADS_PER_CYLINDER] ; ax = cylinder, dl = head
    mov ch, al
    mov al, ah
    and al, 3
    shl al, 6
    or cl, al
    mov dh, dl

    pop ax
    ret

; ----------------------------
; Disk Address Packet (DAP) Structure
; ----------------------------
times 406 - ($ - $$) db 0x90

BOOT_DRIVE              db 0
ERRDATA                 db 0

modificationOffset1: ; Boot FS Offset
    dd 0
    dd 0

align 16
diskAddressPacket:
    db 16, 0                      ; size of DAP (16 bytes)
    dw SECTOR_COUNT_READ          ; number of sectors to read
    dw KERNEL_ORIGIN              ; segment:offset of load destination
    dw 0

modificationOffset2: ; Code offset
    dd 0
    dd 0
msgCommonPrefix       db 13, 10, 'DISK ID: 0x', 0

; ----------------------------
; MBR Partition Table Area (64 bytes)
; ----------------------------

; times 446 - ($ - $$) db 0  ; RE-ENABLE WHEN ON MBR NOT PBR

; Partition table entries (4 * 16 bytes) go here if needed
; Each entry format:
; 0x00 - Boot flag (0x80 active)
; 0x01-03 - CHS start
; 0x04 - Partition type
; 0x05-07 - CHS end
; 0x08-0B - Starting LBA
; 0x0C-0F - Number of sectors

times 1E0h - ($ - $$) db 0  ; DISABLE WHEN ON MBR NOT PBR
bootUUID:
; TODO: PUT UUID HERE

times 510 - ($ - $$) db 0
dw 0xAA55                      ; MBR boot signature

; ; Padding to fill 36 sectors with NOPs (0x90)
; times (512 * 36) - ($ - $$) db 0x90

; ---------------------------------------------------
; postboot - Determine disk access method (LBA or CHS)
; Attempts to use LBA first; falls back to CHS if unsupported
; ---------------------------------------------------

postboot:
    xor ax, ax
    mov ss, ax
    mov sp, 0x7C00    ; Setup stack

    ; Check LBA support using INT 13h AH=41h
    mov dl, [BOOT_DRIVE]
    mov ah, 0x41
    mov bx, 0x55AA
    int 0x13
    jc .fallbackToChs

    cmp bx, 0xAA55
    jne .fallbackToChs

    test cx, 1
    jz .fallbackToChs

; -----------------------------------------
; Use LBA-based disk reading routine
; -----------------------------------------
.useLbaMode:
    cli  ; Disable interrupts
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00
    jmp bootdone   ; Jump to LBA boot routine

; -----------------------------------------
; Fallback to CHS disk reading routine
; -----------------------------------------
.fallbackToChs:
    cli  ; Disable interrupts

    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00

    mov cx, 5                  ; Reset retry count
    mov dx, SECTOR_COUNT_READ  ; Number of sectors to read
    mov bx, KERNEL_ORIGIN      ; Kernel load address

    cmp dword [modificationOffset2+4], 0
    jne .readFailure
    mov esi, [modificationOffset2]

.chsReadLoop:
    pushad  ; save ESI from LBA2CHS

    mov dl, [BOOT_DRIVE]
    xor ah, ah              ; Reset disk system
    int 0x13
    jc .retryResetChs        ; Retry reset if error

    mov dl, [BOOT_DRIVE]
    call convertLbaToChs32  ; Convert LBA to CHS values
    jc .retryResetChs

    mov ah, 0x02  ; BIOS CHS read sectors
    mov al, 1     ; Read 1 sector because of SOME BIOS quirks
    mov dl, [BOOT_DRIVE]
    int 0x13
    jc .retryResetChs      ; Retry on failure

    mov [BOOT_DRIVE], dl  ; Save boot drive number

    popad
    dec dx                ; Decrement sectors remaining
    mov cx, 5             ; Reset retry count for next sector
    inc esi               ; Advance modification offset

    ; Calculate next ES segment for next sector buffer
    push ax
    clc
    xor ax, ax
    add bx, 0x200  ; Advance by 512 bytes
    adc ax, 0
    clc
    shl ax, 12     ; Multiply AX by 0x1000
    push bx
    mov bx, es
    add ax, bx
    mov es, ax
    pop bx
    pop ax

    test dx, dx
    jnz .chsReadLoop  ; More sectors to read

    jmp .readSuccess

.retryResetChs:
    popad
    loop .chsReadLoop
    ; Fallthru read failure

.readFailure:
    mov si, badcodeErrorString3
    call printSi
    jmp haltSystem

.readSuccess:
    ; Continue boot after successful read
    jmp bootdone

; -----------------------------------------------
; Disk Geometry Defaults (Fallback values)
; -----------------------------------------------
SECTORS_PER_TRACK      dw 0x12    ; Default: 18 sectors per track
HEADS_PER_CYLINDER     dw 0x02    ; Default: 2 heads per cylinder
CYLINDERS_IN_DRIVE     dw 0x4F    ; Default: 79 cylinders

; ---------------------------------------------------------------
; Convert LBA address (32-bit) to CHS values for BIOS INT 13h
; Inputs:
;   ESI: LBA address (32-bit)
;   DL: Drive number
; Outputs:
;   CH : Cylinder (bits 0-7)
;   CL : Sector (bits 0-5) | Cylinder (bits 8-9)
;   DH : Head
; ---------------------------------------------------------------
convertLbaToChs32:
    push eax
    pushad

    ; Query drive geometry
    mov dl, [BOOT_DRIVE]
    mov ah, 0x08
    int 0x13
    jc .useFallbackGeometry

    and cl, 0x3F
    mov [SECTORS_PER_TRACK], cl

    inc dh
    mov [HEADS_PER_CYLINDER], dh
    jmp .geometryLoaded

.useFallbackGeometry:
    mov word [SECTORS_PER_TRACK], 18
    mov word [HEADS_PER_CYLINDER], 2

.geometryLoaded:
    popad

    ; ESI = 32-bit LBA
    mov eax, esi
    xor edx, edx

    ; LBA / sectors per track
    movzx ecx, byte [SECTORS_PER_TRACK]
    div ecx

    mov cl, dl
    inc cl

    ; Track / heads per cylinder
    xor edx, edx
    movzx ecx, byte [HEADS_PER_CYLINDER]
    div ecx

    ; EAX = cylinder, EDX = head
    cmp eax, 1023
    ja .chsOutOfRange

    mov dh, dl
    mov ch, al

    shr eax, 2
    and al, 0xC0
    or cl, al

    pop eax
    clc
    ret

.chsOutOfRange:
    pop eax
    stc
    ret

; ---------------------------------------------------------------
; DiskRead16bRM
; Read sectors using either LBA (INT 13h AH=42h) or CHS (INT 13h AH=02h)
; Inputs:
;   ESI : Pointer to Drive-Numbered DAP structure
; ---------------------------------------------------------------
DiskRead16bRM:
    pushad
    push ds
    push es
    
    mov eax, esi
    shr eax, 4
    and ax, 0xF000
    mov ds, ax

    mov dl, [si + 0x10] ; Load drive number
    mov ah, 0x41  ; INT 13h Extensions Check
    mov bx, 0x55AA
    int 0x13
    jc .fallbackCHS
    cmp bx, 0xAA55
    jne .fallbackCHS
    jmp .proceedLBA

.fallbackCHS:
    push es
    mov dl, [si + 0x10] ; Load drive number
    call getDiskGeometry
    mov dx, [si + 2]    ; Load sector count

.readCHSLoop:
    mov cx, 5
.retryCHS:
    pushad
    mov dl, [si + 0x10]
    xor ah, ah                    ; Reset disk
    int 0x13
    jc .CHSError

    ; Prepare segment and offset
    mov bx, [si + 4]    ; Offset (BX)
    mov ah, 0x02                   ; Read Sectors
    mov al, 1                      ; Read 1 sector per call

    ; Compute CHS from LBA
    mov dl, [si + 0x10] ; Drive number
    push esi
    mov esi, [si + 8]   ; Load current LBA
    call convertLbaToChs32
    pop esi

    mov dl, [si + 0x10] ; Drive number
    mov bx, [si + 6]    ; ES segment
    mov es, bx
    mov bx, [si + 4]    ; Offset
    int 0x13            ; BIOS Read Sectors

    jc .CHSError

    ; Update for next iteration
    popad
    inc word [si + 8]   ; Increment LBA by 1
    call .updateDAPMemoryPointers
    dec dx
    test dx, dx
    jnz .readCHSLoop
    pop es
    jmp .done

.CHSError:
    popad
    loop .retryCHS
    pop es
    mov si, badcodeErrorString1
    jmp .errorHandler

.proceedLBA:
    mov cx, 5                     ; Retry counter
.retryLBA:
    mov dl, [si + 0x10]
    xor ah, ah                    ; Reset disk
    int 0x13
    jc .checkLBAError

    mov bx, si                    ; DAP offset in BX
    mov ah, 0x42                  ; Extended Read
    int 0x13
    jc .checkLBAError
    jmp .done

.checkLBAError:
    loop .retryLBA
    mov si, badcodeErrorString2

.errorHandler:
    call printSi
    stc

.done:
    pop es
    pop ds
    popad
    ret
    
; ---------------------------------------------------------------
; Disk Address Packet (DAP) Template (aligned to 16 bytes)
; ---------------------------------------------------------------
align 16
.dapTemplate:
    db 16                    ; DAP size (16 bytes, excluding drive ID)
    db 0                     ; Reserved
    dw SECTOR_COUNT_READ     ; Number of sectors to read
    dw 0x8000                ; Offset (BX)
    dw 0x0000                ; Segment (ES)
    dd 16                    ; Starting LBA (low 32 bits)
    dd 0                     ; Starting LBA (high 32 bits, usually zero)
    dw 0                     ; Drive number (custom field)

; ---------------------------------------------------------------
; Helper: Update DAP Offset/Segment after reading a sector
; Modifies: .dap Offset (0x04) and Segment (0x06) fields
; ---------------------------------------------------------------
.updateDAPMemoryPointers:
    pusha
    xor cx, cx
    mov bx, [si + 4]
    add bx, 0x200
    adc cx, 0
    shl cx, 12
    add word [si + 6], cx
    mov [si + 4], bx
    popa
    ret

align 16
diskReadParams:
    db 16                   ; size of DAP (16 bytes) EXCLUDING drive id
    db 0                    ; reserved (1 byte)
    dw SECTOR_COUNT_READ    ; Operation size (bytes to read)
    dw 0x8000               ; offset (BX)
    dw 0x0000               ; segment (ES)
    dd 16                   ; Lower 32 bits of starting sector
    dd 0                    ; Upper 32 bits of starting sector (almost always 0)
    db 0                    ; drive number



; ---------------------------------------------------------------
; Shift Factors (Used in certain offset computations)
; ---------------------------------------------------------------
dd 0 ; slight offset

; ---------------------------------------------------------------
; Error Messages
; ---------------------------------------------------------------
badcodeErrorString1 db 13, 10, 'ERR: 0x0BCE', 0
badcodeErrorString2 db 13, 10, 'ERR: 0x1BCE', 0
badcodeErrorString3 db 13, 10, 'ERR: 0x1CBD', 0

; ---------------------------------------------------------------
; Get Disk Geometry using BIOS INT 13h AH=08h
; Inputs:
;   DL - BIOS drive number (e.g., 0x00 = floppy, 0x80 = HDD)
; Outputs:
;   SECTORS_PER_TRACK     - Updated with sectors per track
;   HEADS_PER_CYLINDER    - Updated with number of heads
;   CYLINDERS_IN_DRIVE    - Updated with total number of cylinders
; Sets Carry Flag on failure and uses fallback geometry.
; ---------------------------------------------------------------
getDiskGeometry:
    push ax
    push bx
    push cx
    push dx

    mov ah, 0x08
    int 0x13
    jc .error           ; On error, fallback to defaults

    ; Update SECTORS_PER_TRACK (bits 0-5 of CL)
    push cx
    and cl, 0b00111111
    mov [SECTORS_PER_TRACK], cl
    pop cx

    ; Extract 10-bit Cylinder Number (CH + CL[7:6])
    mov ax, cx
    and al, 0xC0        ; Mask bits 7-6 of CL
    shr al, 6           ; Align bits to AL[1:0]
    shl ax, 8           ; Shift to AX[9:8]
    movzx bx, ch        ; CH into BX
    or ax, bx           ; Combine for full 10-bit cylinder
    mov [CYLINDERS_IN_DRIVE], ax

    ; Heads per cylinder = DH + 1
    inc dh
    mov [HEADS_PER_CYLINDER], dh

    pop dx
    pop cx
    pop bx
    pop ax
    ret

.error:
    ; Fallback defaults on failure
    mov word [SECTORS_PER_TRACK], 18
    mov word [HEADS_PER_CYLINDER], 2
    stc                    ; Signal error via Carry Flag
    pop dx
    pop cx
    pop bx
    pop ax
    ret

printSi:
    lodsb
    test al, al
    jz .done
    mov ah, 0x0E
    int 0x10
    jmp printSi
.done:
    ret


; Buffer for Drive Parameters
align 16
driveParams:
    times 0x4F db 0    ; BIOS may write up to 0x4F bytes

; ---------------------------------------------------------------
; Inputs:
;   DL - BIOS drive number
; Outputs:
;   BX - Bytes per sector (0 on failure)
; Sets Carry Flag on failure.
; ---------------------------------------------------------------

getSectorSize:
    push bp
    mov bp, sp
    sub sp, 2
    push si
    push ds

    ; DS:SI must point to driveParams
    xor si, si
    mov ds, si
    mov si, driveParams

    ; Buffer size
    mov word [si], 0x1A

    ; BIOS Extended Get Drive Parameters
    pusha  ; NEVER TRUST THE BIOS TO NOT FUCK UP YOUR REGISTERS
    mov ah, 0x48
    int 0x13
    jc .fail

    mov bx, [si + 0x18]
    mov [bp - 2], bx
    popa

    mov bx, [bp - 2]

    ; Success: clear carry
    clc
    jmp .done

.fail:
    popa
    xor bx, bx
    stc

.done:
    pop ds
    pop si
    add sp, 2
    pop bp
    ret


bootdone:
    mov ax, 0x0003
    int 0x10

    xor ax, ax
    mov ds, ax
    mov es, ax

    ; DOC: u8 bootdrive; u8 shln; u8 shrn; u8 logSS; u32 kernelSize; u32 sectorSize
    mov bp, sp   ; no need for any extra shit
    sub sp, 4*8  ; NVars 8 rn

    mov si, welcomeTitle
    call printSi

    ; Properly load boot information from BIOS savepoint cuz idk
    mov di, modificationOffset1
    mov si, 0x6800
    mov cx, 32
    rep movsb

    mov dl, [BOOT_DRIVE]
    mov [bp - 1], dl

    ; Set default shift factors (sector size = 512)
    mov byte [bp - 2], 0
    mov byte [bp - 3], 0

    ; Set up GPT Disk UUID into 0x6000  NOTE: THIS DOESNT WORK ANYMORE CUZ THIS IS PBR NOT MBR
    ; mov si, 0x7E38
    ; mov di, 0x7200
    ; mov cx, 16/4
    ; rep movsd
    
    ; Set up UUID into 0x7000
    mov si, bootUUID
    mov di, 0x7000
    mov cx, 16/4
    rep movsd
    
    ; Set UEFI Table pointer to NULL
    mov dword [0x7010], 0
    mov dword [0x7014], 0

    ; Boot String
    mov dword [0x7018], 0x7400
    mov dword [0x701C], 0

    ; Boot Address
    mov dword [0x7020], (SETUP_LOAD_ADDRESS & 0xFFFFFFFF)
    mov dword [0x7024], (SETUP_LOAD_ADDRESS >> 32)

    mov dword [0x7028], 0   ; BIOS BOOT AND OTHER FLAGS
    mov byte  [0x702C], dl  ; BOOT DRIVE

    mov si, bootCmdLine
    mov di, 0x7400
    call copyStr

    ; Device type detection (via DL)
    cmp dl, 0x80
    jb .handleFloppy  ; < 0x80 = FDD
    cmp dl, 0x90
    jb .handleHdd     ; HDD (0x80 - 0x90)
    cmp dl, 0xF0
    jb .handleCdrom   ; CD-ROM (0x90 - 0xEF)

    jmp .handle512    ; Unknown device, fallback

.handleCdrom:
    mov byte [bp - 2], 0
    mov byte [bp - 3], 2

    ; Load kernel start addr into DAP
    mov eax, [modificationOffset1]
    add eax, [BaseKOFFS]
    pushf  ; carry
    mov [diskReadParams+0x08], eax

    mov eax, [modificationOffset1+4]
    popf  ; carry
    adc eax, [BaseKOFFS + 4]
    mov [diskReadParams+0x0C], eax
    
    jmp .multiCommonHandle

.handleHdd:
    call getSectorSize
    jc .defaultShiftFactors
    test bx, bx
    jz .defaultShiftFactors

    ; Initialize shift factors
    mov byte [bp - 2], 0
    mov byte [bp - 3], 0
    xor cx, cx  ; Attempt counter = 0

.calcShift:
    cmp cx, 64
    jae .defaultShiftFactors
    inc cx

    cmp bx, STD_SECTSIZE
    jb .shiftLeft
    ja .shiftRight

    jmp .handle512  ; Already 2048... or error idk

.shiftLeft:
    shl bx, 1
    inc byte [bp - 2]
    jmp .calcShift

.shiftRight:
    shr bx, 1
    inc byte [bp - 3]
    jmp .calcShift

.defaultShiftFactors:
    mov byte [bp - 2], 0
    mov byte [bp - 3], 0
    jmp .handle512

.handleFloppy:
    mov byte [bp - 2], 0
    mov byte [bp - 3], 0
    ; Reserved for future floppy size logic
    ; Currently defaults to 512-byte sector

.handle512:
    ; Load kernel start addr into DAP
    mov eax, [modificationOffset2]
    add eax, [BaseKOFFS]
    pushf  ; carry
    mov [diskReadParams+0x08], eax

    mov eax, [modificationOffset2 + 4]
    popf  ; carry
    adc eax, [BaseKOFFS + 4]
    mov [diskReadParams+0x0C], eax

.multiCommonHandle:
    mov si, welcomeTitle
    call printSi

    ; Shiftin
    mov  cl,  [bp - 3]
    mov  ax,  [diskReadParams + 0x0A]
    shrd word [diskReadParams + 0x08], ax, cl
    mov  ax,  [diskReadParams + 0x0C]
    shrd word [diskReadParams + 0x0A], ax, cl
    mov  ax,  [diskReadParams + 0x0E]
    shrd word [diskReadParams + 0x0C], ax, cl
    shr  word [diskReadParams + 0x0E], cl
    mov  cl,  [bp - 2]
    mov  ax,  [diskReadParams + 0x0C]
    shld word [diskReadParams + 0x0E], ax, cl
    mov  ax,  [diskReadParams + 0x0A]
    shld word [diskReadParams + 0x0C], ax, cl
    mov  ax,  [diskReadParams + 0x08]
    shld word [diskReadParams + 0x0A], ax, cl
    shl  word [diskReadParams + 0x08], cl

    mov si, welcomeTitle
    call printSi

    ; SIZE CALC
    mov edx, STD_SECTSIZE  ; TEMPVAL FOR LATER EQ

    ; ADVANCE TECHNIQUE: OPERATIVE REVERSE --- EDX CONVERT TO PHYS SS
    mov cl, [bp - 2]
    shr edx, cl
    mov cl, [bp - 3]
    shl edx, cl
    
    ; Now EDX=DiskSectSize -- round up nBytes to it
    mov ebx, edx
    mov eax, [BaseKSIZE]

    lea ecx, [ebx - 1]
    add eax, ecx

    neg ebx
    and eax, ebx
    mov edx, eax  ; EDX = alignup(*BaseKSIZE, DiskSectorSize)
    mov [bp - 8], edx

loadCoreImage:
    mov si, anotherWelcoming
    call printSi
    mov si, welcomeTitle
    call printSi

    push edx
    xor dx, dx
    mov es, dx

    mov dl, [bp - 1]

    cmp dl, 0x90
    jb .setup512   ; Floppy/Hard Drive (dl < 90)
    cmp dl, 0xF0
    jb .setup2048  ; CDROM Drive (dl < F0)

    jmp .setup512  ; Default to 512-byte sector for unknown devices (to be extended for others)

.setup2048:
    mov byte [bp - 4], 11
    add edx, 2047  ; round up to nearest 2048-byte sector
    shr edx, 11    ; divide by 2048
    mov [diskReadParams + 2], dx  ; sector count
    pop edx

    jmp .setupReadop

.setup512:
    mov ebx, STD_SECTSIZE
    mov cl, [bp - 3]
    shl ebx, cl
    mov cl, [bp - 2]
    shr ebx, cl   ; EBX = actual sector size (e.g., 512)

    push eax
    mov eax, ebx  ; sector size
    xor ecx, ecx
    
    ; Calculates log2 of EBX -> result in ECX
    call calcLog2

    pop eax
    dec ebx
    add eax, ebx  ; round up to next sector boundary
    inc ebx
    shr eax, cl   ; divide by sector size to get sector count
    mov [bp -  4], cl
    mov [bp - 12], ebx
    mov [diskReadParams + 2], ax

    pop edx

.setupReadop:
    mov word [diskReadParams + 4], SETUP_LOAD_ADDRESS  ; buffer offset
    mov word [diskReadParams + 6], 0x0000  ; buffer segment

    mov cl, [bp - 1]
    mov byte [diskReadParams + 0x10], cl

    jmp process64KiBPlus

sectorLog:
    dd LOG_STD_SECTSIZE  ; Default to 512

sectorSize:
    dd STD_SECTSIZE  ; Default to 512


; EDX MUST BE NBYTES
process64KiBPlus:
    mov si, anotherWelcoming
    call printSi

    mov esi, diskReadParams  ; pointer to DAP structure

    mov ecx, edx     ; copy filesize to ecx for chunk math

.readLoop:
    mov eax, ecx

    push cx
    mov cl, [bp - 4]
    xor ebx, ebx
    mov bx, 1
    shl bx, cl  ; BX = SectorSize
    pop cx

    lea eax, [ecx + ebx - 1]
    cmp ecx, UPPER_READ_LIMIT  ; chunk size = 32KiB
    jb .dontChangeECX
    mov eax, UPPER_READ_LIMIT

.dontChangeECX:
    push ecx  ; save remaining filesize
    mov cl, [bp - 4]
    shr eax, cl
    mov [diskReadParams + 0x2], ax
    mov esi, diskReadParams  ; pointer to DAP structure
    call DiskRead16bRM
    jc PrintReadopFailed

    pop ecx   ; restore remaining filesize
    sub ecx, UPPER_READ_LIMIT

    clc
    xor ebx, ebx
    add word [diskReadParams + 4], UPPER_READ_LIMIT  ; increment segment in buffer (64KiB / 16 bytes per segment)
    adc ebx, 0
    shl ebx, 12
    add word [diskReadParams + 6], bx                ; increment segment in buffer (64KiB / 16 bytes per segment)

    clc
    add dword [diskReadParams +  8], eax  ; increment LBA by 64KiB in sectors
    adc dword [diskReadParams + 12], 0    ; process carry

    cmp ecx, 0
    jg .readLoop

    jmp .done

.readAllOnce:
    mov esi, diskReadParams   ; pointer to DAP structure
    call DiskRead16bRM
    jc PrintReadopFailed

.done:
    mov si, anotherWelcoming
    call printSi
    mov si, welcomeTitle
    call printSi
    mov si, welcomeTitle
    call printSi
    mov si, anotherWelcoming
    call printSi

    xor dx, dx
    mov ds, dx
    mov es, dx
    mov fs, ax
    mov gs, ax

    pushad ; Now we validate CRC32 of boot file
    mov edx, [BaseKCHK]

    mov si, newline
    call printSi

    mov esi, SETUP_LOAD_ADDRESS
    mov ecx, [BaseKSIZE]

    mov eax, 0x0
    call hashCrc32
    cmp eax, edx
    jnz ERROR_INVALID_HASH

    mov esi, Matchs
    call printSi

    popad
    
    mov esi, 0x7000  ; our zero-page like struct

    push word 0x0000
    push word SETUP_LOAD_ADDRESS + 0x40  ; +0x40 cuz DOS HEADER cuz PE/COFF cuz EFI
    mov eax, 0x2BADA559    ; move Magic value into EAX for boot detection
    retf                   ; far return to 0x0000:F840

    ; fallback halt if return fails

PrintReadopFailed:
    xor ax, ax
    mov es, ax
    mov si, ReadopFailed
    call ErrManCommon

    jmp haltSystem
    ret

ERROR_INVALID_HASH:
    push eax
    push edx
    xor ax, ax
    mov ds, ax
    mov si, CHCKSM_INVALID
    call ErrManCommon
    pop edx
    pop eax

    jmp haltSystem
    ret

ErrManCommon:
    mov word [clearScreen.attrib], 0x0420  ; Dark red for maximum effect
    call clearScreen
    call printSi
    ret

    
ReadopFailed:
    db "FATAL ERROR: READ OPERATION FAILED. PLEASE REBOOT YOUR MACHINE OR RE-EVALUATE SOURCE", 0

Matchs:
    db 13, 10, "Loading kernel... (more like kernel loaded but whatever)", 0


CHCKSM_INVALID:
    db "ERROR: CHECKSUM INVALID. YOUR SYSTEM BINARIES MAY BE CRITICALLY CORRUPTED..."  ; No \0 because the next line does that
; ... yea im efficient what can i say

newline:
    db 13, 10, 0

anotherWelcoming:
    db 13, 10, "Welcome after Process!", 0

welcomeTitle:
    db 13, 10, "Welcome cro!", 0

bootCmdLine:
    db "IDFK", 0

; HASH_CRC32
; regs: ESI: ptr, ECX: n_bytes
hashCrc32:
    push bp
    mov bp, sp
    sub sp, 4
    pushad
    mov eax, 0xFFFFFFFF

    mov ebx, esi
    shr ebx, 16
    shl ebx, 12
    mov fs, bx

.loop0: ; for (uint20_t FSSI, ECX = 0, len; ECX > 0; {FSSI++; ECX--}) {
    xor al, fs:[si] ; crc ^= data[i];
    xchg edi, ecx         ; // put ECX in EDI temporarily
    mov ecx, 8
.loop1: ; for (uint16_t CX = 8; CX > 0; CX--) {
    shr eax, 1
    jnc .no_xor_secret
    xor eax, 0xEDB88320
.no_xor_secret:
    loop .loop1 ; }
    xchg edi, ecx         ; // restore ECX from EDI

    mov dx, fs
    shr dx, 12
    add si, 1
    adc dx, 0
    shl dx, 12
    mov fs, dx

    dec ecx
    jnz .loop0 ; }   Loop a 32 bit ECX

    not eax
    mov [bp - 4], eax
    xor bx, bx
    mov fs, bx
    popad
    mov eax, [bp - 4]
    add sp, 4
    pop bp
    ret

; strlen: DS:SI = ptr to null-terminated string
; returns AX = length

strlen:
    xor bx, bx
.strl01:
    cmp byte [si + bx], 0
    je .strend
    inc bx
    jmp .strl01
.strend:
    ret

SWAP_BUFFER:
    dd 0

clearScreen:
    push es
    push di
    push ax
    push cx

    mov ax, 0xB800
    mov es, ax
    xor di, di          ; Point DI to video memory
    mov ax, [.attrib]   ; 'Space' character (0x20) with attribute (0x07 / black on white)
    mov cx, 2000        ; 80x25 screen = 2000 characters

    rep stosw           ; Fill the screen with spaces (clears everything)

    pop cx
    pop ax
    pop di
    pop es
    ret

.attrib:
    dw 0x0720

hw:
    db "Hello, World!", 0

calcLog2:
    shr eax, 1
    inc ecx
    test eax, eax
    jnz calcLog2
    dec cl              ; This is the off-by-one I was reffering to

    ret

copyStr:
    lodsb
    stosb
    test al, al
    jz .done
    jmp copyStr
.done:
    ret




times (SECTOR_COUNT_BYTES - ($ - $$) - 24)/8 dq 0
times (SECTOR_COUNT_BYTES - ($ - $$) - 24)   db 0

BaseKOFFS dq 0
BaseKSIZE dq 0
BaseKCHK  dd 0

times SECTOR_COUNT_BYTES - ($ - $$) db 0
