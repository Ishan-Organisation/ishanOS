[org 0x7C00]
bits 16

KERNEL_OFFSET equ 0x1000

start:
    mov [BOOT_DRIVE], dl

    mov bp, 0x9000
    mov sp, bp

    call load_kernel
    call switch_to_pm

    jmp $

load_kernel:
    mov ah, 0x00
    mov dl, [BOOT_DRIVE]
    int 0x13

    mov ax, 0x0000
    mov es, ax
    mov bx, KERNEL_OFFSET

    mov ah, 0x02
    mov al, 32             
    mov ch, 0x00
    mov dh, 0x00
    mov cl, 0x02
    mov dl, [BOOT_DRIVE]
    int 0x13

    jc disk_error
    ret

disk_error:
    jmp $


gdt_start:
    dq 0x0000000000000000

gdt_code:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 10011010b
    db 11001111b
    db 0x00

gdt_data:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 10010010b
    db 11001111b
    db 0x00

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start



switch_to_pm:
    cli
    lgdt [gdt_descriptor]

    mov eax, cr0
    or eax, 1
    mov cr0, eax

    jmp CODE_SEG:init_pm



[bits 32]
init_pm:
    mov ax, DATA_SEG
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    mov ebp, 0x90000
    mov esp, ebp

    
    jmp KERNEL_OFFSET

BOOT_DRIVE db 0

times 510-($-$$) db 0
dw 0xAA55
