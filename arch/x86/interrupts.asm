global keyboard_handler_asm
extern keyboard_handler

keyboard_handler_asm:
    pusha
    cld
    call keyboard_handler
    popa
    iret
