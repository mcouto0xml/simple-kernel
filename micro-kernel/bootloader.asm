BITS 16
ORG 0x7C00

; Limpando os registradores (BIOS não garante isso) 
start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00
    sti

    mov si, msg

.print:
    lodsb
    or al, al
    jz .after_msg
    mov ah, 0x0E
    int 0x10
    jmp .print

.after_msg:

    ; Carregar kernel
    mov bx, 0x0000
    mov es, 0x1000  

    mov ah, 0x02          
    mov al, 0xFF          
    mov ch, 0x00
    mov cl, 0x02         
    mov dh, 0x00
    mov dl, 0x80       
    int 0x13
    jc disk_error

    push 0x0000
    push 0x1000
    retf                  

; Caso dê um erro
disk_error:
    mov si, err_msg
.errloop:
    lodsb
    or al, al
    jz .errloop
    mov ah, 0x0E
    int 0x10
    jmp .errloop

msg db "Bootloader: carregando kernel...",0x0D,0x0A,0
err_msg db "ERRO: falha no disco!",0x0D,0x0A,0

; Assinatura do setor
times 510-($-$$) db 0
dw 0xAA55
