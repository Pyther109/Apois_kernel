.section .text
.global _start

_start:
    msr daifset, #2
    
    bl kernel_main

1:  b 1b

