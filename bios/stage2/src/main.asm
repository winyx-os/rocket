BITS 16
ORG 0x1000

start:
    xor ax, ax
    mov ds, ax
    mov es, ax

    mov si, msg
    call print

hang:
    hlt
    jmp hang

; Display a null-terminated string in BIOS teletype text mode.
; SI = pointer to string base
print:
    push ax
    push bx
    push si

    mov ah, 0x0e

.next:
    lodsb

    test al, al
    jz .eos

    int 0x10

    jmp .next

.eos:
    pop si
    pop bx
    pop ax
    ret

msg: db "Hello I am Stage 2!", 13, 10, 0

times 512 - ($ - $$) db 0