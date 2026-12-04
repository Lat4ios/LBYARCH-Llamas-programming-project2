;   John Christian, Llamas,   Section S30E
; Scalar SIMD
;   MOVSD - move one double value
;   MULSD - multiply two scalar double values
;   ADDSD - add two scalar double values

BITS 64
DEFAULT REL

SECTION .text
GLOBAL daxpy_asm

daxpy_asm:
    mov     r10, [rsp + 40]          ; Get the address of output array Z
    xor     eax, eax                 ; i = 0

loop_start:
    cmp     eax, ecx                 ; Check whether i >= n
    jge     loop_end                 ; Ends the loop

    movsd   xmm0, [r8 + rax*8]       ; XMM0 = X[i]
    mulsd   xmm0, xmm1               ; XMM0 = X[i] * A
    addsd   xmm0, [r9 + rax*8]       ; XMM0 = XMM0 + Y[i]
    movsd   [r10 + rax*8], xmm0      ; Z[i] = result

    inc     eax                      ; i++
    jmp     loop_start

loop_end:
    ret
