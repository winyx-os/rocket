BITS 16
ORG 0x1000

start:
    xor ax, ax
    mov ds, ax
    mov es, ax

    mov si, msg
    call print

; Now what we are going to do is:
; * loading the GDT
; * enabling protected mode

    cli

    lgdt [gdt_descriptor]

    mov eax, cr0
    or eax, 1
    mov cr0, eax

    jmp 0x08:init_protected_mode

hang:
    hlt
    jmp hang

%include "gdt.asm"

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

BITS 32

init_protected_mode:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    mov esp, 0x90000

    mov edi, 0xb8000
    mov word [edi], (0xf << 8) | 'A'

hang32:
    hlt
    jmp hang32

times 512 - ($ - $$) db 0