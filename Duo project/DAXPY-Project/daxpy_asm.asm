.code

; x86-64 version of DAXPY
; n is in ECX, A is in XMM1
; X is in R8, Y is in R9, and Z is on the stack

daxpy_asm PROC
    mov r10, QWORD PTR [rsp+40] ; address of Z
    xor eax, eax                ; i = 0

loop_start:
    cmp eax, ecx                ; check if i == n
    jge loop_end

    movsd xmm0, QWORD PTR [r8+rax*8] ; load X[i]
    mulsd xmm0, xmm1                 ; X[i] * A
    addsd xmm0, QWORD PTR [r9+rax*8] ; add Y[i]
    movsd QWORD PTR [r10+rax*8], xmm0 ; save Z[i]

    inc eax                     ; i++
    jmp loop_start

loop_end:
    ret

daxpy_asm ENDP

END
