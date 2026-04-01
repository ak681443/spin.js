; ============================================================================
; Kernel Entry Point
; Calls the C kernel main function
; ============================================================================

[BITS 32]
[EXTERN kernel_main]

global _start

_start:
    call kernel_main
    jmp $               ; Hang if kernel_main returns
