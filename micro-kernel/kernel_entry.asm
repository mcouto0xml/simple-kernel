[BITS 16]
org 0x0000

start_entry:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00

    lgdt [gdt_desc]
    mov eax, cr0
    or eax, 1
    mov cr0, eax

    ; Far jump para protected mode
    push dword 0x08
    push dword protected_start
    retf

; ===============================
; GDT
; ===============================
gdt_start:
    dd 0x0
    dd 0x0

    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 0x9A
    db 0xCF
    db 0x00

    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 0x92
    db 0xCF
    db 0x00
gdt_end:

gdt_desc:
    dw gdt_end - gdt_start - 1
    dd gdt_start

; ===============================
; Protected mode
; ===============================
[BITS 32]
extern kernel_main
protected_start:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x9FC00

    call kernel_main

hang:
    cli
    hlt
    jmp hang
