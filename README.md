<!-- Llamas, John Christian C. - Section S30E -->

# DAXPY Project

**Name:** Llamas, John Christian C.  
**Section:** S30E

## About the Project

This project implements the DAXPY operation using C and x86-64 Assembly.

The formula is:

`Z[i] = a * X[i] + Y[i]`

The program calculates the result using both versions and compares their
correctness and execution time.

## Files

-   `main.c` - Main program. It creates the arrays, runs the tests, and
    measures the time.
-   `daxpy_c.c` - DAXPY code written in C.
-   `daxpy_asm.asm` - DAXPY code written in Assembly.
-   `README.md` - Project information.

## Assembly Instructions

The assembly code uses XMM registers and these scalar SIMD instructions:

-   `MOVSD` - Moves a double value.
-   `MULSD` - Multiplies double values.
-   `ADDSD` - Adds double values.

## How to Compile and Run

Open Command Prompt in the project folder and enter these commands:

``` cmd
D:\SASM\NASM\nasm.exe -f win64 daxpy_asm.asm -o daxpy_asm.obj

"C:\msys64 C\mingw64\bin\gcc.exe" -O2 -m64 -c main.c -o main.o

"C:\msys64 C\mingw64\bin\gcc.exe" -O2 -m64 -c daxpy_c.c -o daxpy_c.o

"C:\msys64 C\mingw64\bin\gcc.exe" -m64 main.o daxpy_c.o daxpy_asm.obj -o daxpy.exe

daxpy.exe
```

These commands use the NASM and GCC locations on my computer.

## Test Results

The program was tested using three array sizes. Each version was
measured over 30 runs.

  Array Size     C Time (ms)   Assembly Time (ms)   Speedup
  ------------ ------------- -------------------- ---------
  2\^20             1.160027             0.816893    1.420x
  2\^24            21.929840            20.608720    1.064x
  2\^28           367.293617           345.76644     1.062x

## Correctness

All tests passed.

-   The C output matched the expected DAXPY calculation.
-   The Assembly output matched the C output.
-   The largest test size, 2\^28, also completed successfully.

The first ten output values were:

`0.50 0.80 1.10 1.40 1.70 2.00 2.30 2.60 2.90 3.20`

Debug Mode Analysis

The x86-64 assembly implementation outperformed the C implementation in both tested vector sizes. For 2^20 elements, assembly achieved a speedup of 2.987x, while for 2^24 elements, it achieved a speedup of 1.798x. This indicates that the assembly implementation performed better than the C implementation under Debug configuration.

Release Mode Analysis

In Release mode, the performance difference was smaller. Assembly was slightly faster for 2^20 elements, with a speedup of 1.012x. However, for 2^24 elements, the C implementation was faster, with an assembly speedup of 0.918x. This suggests that compiler optimizations significantly improve the C implementation's performance.

Overall Analysis

The results demonstrate that assembly does not always outperform optimized C code. Debug mode showed a considerable advantage for assembly, while Release mode was able to produce a more competitive result. Compiler optimization, memory access, and execution overhead can influence the performance of both implementations.

## Conclusion

The DAXPY operation was successfully implemented in both C and Assembly.
Both versions passed the correctness tests for all three array sizes.
The benchmark showed that Assembly was slightly faster for all test compared to C.
