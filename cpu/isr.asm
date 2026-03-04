bits 32

extern _isr_handler

%macro ISR_NOERR 1
global _isr%1
_isr%1:
    cli
    push byte 0
    push byte %1
    jmp _isr_common
%endmacro

_isr_common:
    pusha
    call _isr_handler
    popa
    add esp, 8
    sti
    iret

ISR_NOERR 0
ISR_NOERR 1
