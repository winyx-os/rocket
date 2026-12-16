BITS 16
ORG 0x7c00

; Boots from a floppy.
; Does not require any filesystem for now.

start:
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ax, 0x8000
    mov ss, ax
    mov sp, 0xf000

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

msg: db `Hello, world!\r\n`

times 510 - ($ - $$) db 0
dw 0xaa55