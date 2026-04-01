; ============================================================================
; Linux From Scratch - Stage 1 Bootloader
; Loads the second stage bootloader from disk into memory
; ============================================================================

[BITS 16]
[ORG 0x7C00]

KERNEL_OFFSET equ 0x1000    ; Memory offset where we'll load the kernel

; BIOS sets boot drive in dl; save it
mov [BOOT_DRIVE], dl

; Set up stack
mov bp, 0x9000
mov sp, bp

; Print boot message
mov si, MSG_BOOT
call print_string

; Load kernel from disk
call load_kernel

; Switch to 32-bit protected mode
call switch_to_pm

; We should never get here
jmp $

; ============================================================================
; Print a null-terminated string pointed to by SI
; ============================================================================
print_string:
    pusha
    mov ah, 0x0E        ; BIOS teletype function
.loop:
    lodsb               ; Load byte from SI into AL
    cmp al, 0
    je .done
    int 0x10            ; Print character
    jmp .loop
.done:
    popa
    ret

; ============================================================================
; Print a hex value in DX
; ============================================================================
print_hex:
    pusha
    mov cx, 4           ; 4 hex digits
.loop:
    dec cx
    mov ax, dx
    shr dx, 4
    and ax, 0xF
    add al, '0'
    cmp al, '9'
    jle .step2
    add al, 7           ; 'A' - '0' - 10
.step2:
    mov bx, HEX_OUT + 2
    add bx, cx
    mov [bx], al
    cmp cx, 0
    je .done
    jmp .loop
.done:
    mov si, HEX_OUT
    call print_string
    popa
    ret

HEX_OUT: db '0x0000', 0

; ============================================================================
; Load kernel sectors from disk
; ============================================================================
load_kernel:
    mov si, MSG_LOAD_KERNEL
    call print_string

    mov bx, KERNEL_OFFSET   ; Load to KERNEL_OFFSET
    mov dh, 30              ; Load 30 sectors (15KB)
    mov dl, [BOOT_DRIVE]

    mov ah, 0x02            ; BIOS read sector function
    mov al, dh              ; Number of sectors
    mov ch, 0               ; Cylinder 0
    mov cl, 2               ; Start from sector 2
    mov dh, 0               ; Head 0

    int 0x13                ; BIOS disk interrupt
    jc disk_error           ; Jump if carry flag set (error)

    pop dx
    cmp al, 30
    jne disk_error

    mov si, MSG_LOAD_DONE
    call print_string
    ret

disk_error:
    mov si, MSG_DISK_ERR
    call print_string
    jmp $

; ============================================================================
; GDT - Global Descriptor Table
; ============================================================================
gdt_start:

gdt_null:               ; Mandatory null descriptor
    dd 0x0
    dd 0x0

gdt_code:               ; Code segment descriptor
    dw 0xFFFF           ; Limit (bits 0-15)
    dw 0x0              ; Base (bits 0-15)
    db 0x0              ; Base (bits 16-23)
    db 10011010b        ; Access byte: present, ring 0, code segment, executable, readable
    db 11001111b        ; Flags: 4KB granularity, 32-bit mode + Limit (bits 16-19)
    db 0x0              ; Base (bits 24-31)

gdt_data:               ; Data segment descriptor
    dw 0xFFFF
    dw 0x0
    db 0x0
    db 10010010b        ; Access byte: present, ring 0, data segment, writable
    db 11001111b
    db 0x0

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1  ; GDT size
    dd gdt_start                 ; GDT address

CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start

; ============================================================================
; Switch to 32-bit Protected Mode
; ============================================================================
switch_to_pm:
    cli                     ; Disable interrupts
    lgdt [gdt_descriptor]   ; Load GDT

    mov eax, cr0
    or eax, 0x1            ; Set PE (Protection Enable) bit
    mov cr0, eax

    jmp CODE_SEG:init_pm    ; Far jump to flush pipeline

[BITS 32]
init_pm:
    mov ax, DATA_SEG        ; Update segment registers
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    mov ebp, 0x90000       ; Set up stack in protected mode
    mov esp, ebp

    call KERNEL_OFFSET      ; Jump to kernel entry point

    jmp $                   ; Hang if kernel returns

; ============================================================================
; Data
; ============================================================================
BOOT_DRIVE:     db 0
MSG_BOOT:       db 'Booting Linux From Scratch...', 13, 10, 0
MSG_LOAD_KERNEL: db 'Loading kernel into memory...', 13, 10, 0
MSG_LOAD_DONE:  db 'Kernel loaded successfully.', 13, 10, 0
MSG_DISK_ERR:   db 'Disk read error!', 13, 10, 0

; ============================================================================
; Boot sector padding and magic number
; ============================================================================
times 510 - ($ - $$) db 0
dw 0xAA55
