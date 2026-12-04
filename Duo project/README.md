# DAXPY Project

## Group members

- Add the names of all group members here.

## Program description

This program compares a C version and an x86-64 assembly version of DAXPY.
The formula is:

`Z[i] = A * X[i] + Y[i]`

The program uses double-precision values for A, X, Y, and Z.

## Files

- `main.c` - main program, array initialization, timing, and correctness check
- `daxpy_c.c` - C version of the DAXPY function
- `daxpy_asm.asm` - x86-64 assembly version using scalar SSE2 instructions

## Test sizes

The program tests 2^20, 2^24, and 2^27 elements. The largest test is set to 2^27 for this computer.

Three arrays are allocated: X, Y, and Z. Each element is a double (8 bytes). The 2^27 test therefore needs about 3 GiB for the arrays, plus memory used by Windows and the program.

## Timing

Each kernel is executed 30 times. Only the calls to the kernel are inside the timed section. Array initialization and correctness checking are outside the timed section.

## Assembly instructions

The assembly version uses basic loop instructions and scalar SSE2 floating-point instructions:

- `MOVSD` - move one double value
- `MULSD` - multiply scalar double values
- `ADDSD` - add scalar double values

No AVX instructions or packed-vector operations are used.

## Build and run

1. Open `DAXPY-Project.sln` in Visual Studio.
2. Select the `x64` platform.
3. Select `Release` for performance timing.
4. Build the solution.
5. Run the program.

Before the 2^27 test, the program checks available physical memory. If there is not enough memory, or an array allocation fails, it prints a message and continues.

## Results and screenshots

After running the program, add the measured execution times, a short comparison and analysis, and screenshots of the C and assembly correctness checks here. Add the required short demonstration videos to the GitHub repository as well.
