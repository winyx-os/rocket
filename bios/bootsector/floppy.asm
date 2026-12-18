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

; Save the boot drive ID, which is stored in DL by the BIOS
    mov [drvno], dl

; Reset disk
    xor ax, ax
    int 0x13
    jc error

; Load the stage 2 at 0x100:0
    push es
    mov ax, 0x100
    mov es, ax
    xor bx, bx

    mov ah, 0x02
    mov al, 1
    xor ch, ch
    mov cl, 2
    xor dh, dh
    mov dl, [drvno]
    int 0x13
    jc error
    pop es

    jmp 0x100:0

hang:
    hlt
    jmp hang

error:
    mov si, .msg
    call print

    jmp hang

.msg: db "Boot failed. Please reboot your computer.", 0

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

drvno: db 0

msg0: db "Loaded stage 2.", 13, 10, 0

times 510 - ($ - $$) db 0
dw 0xaa55