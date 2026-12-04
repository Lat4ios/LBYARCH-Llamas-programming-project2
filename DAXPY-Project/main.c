// John Christian, Llamas,   Section S30E

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

// Functions written in C and x86-64 assembly
void daxpy_c(int n, double a, double* x, double* y, double* z);
void daxpy_asm(int n, double a, double* x, double* y, double* z);

#define NUMBER_OF_RUNS 30
#define CHECK_BLOCK_SIZE 65536
#define LARGE_VECTOR_SIZE (1 << 28)

// Get the average time of the C kernel.
double time_c(int n, double a, double* x, double* y, double* z)
{
    LARGE_INTEGER start, end, frequency;
    int i;

    QueryPerformanceFrequency(&frequency);

    // Warm-up call is not included in the measured time.
    daxpy_c(n, a, x, y, z);

    QueryPerformanceCounter(&start);
    for (i = 0; i < NUMBER_OF_RUNS; i++) {
        daxpy_c(n, a, x, y, z);
    }
    QueryPerformanceCounter(&end);

    return (double)(end.QuadPart - start.QuadPart) * 1000.0 /
           (double)frequency.QuadPart / NUMBER_OF_RUNS;
}

// Get the average time of the assembly kernel. 
double time_asm(int n, double a, double* x, double* y, double* z)
{
    LARGE_INTEGER start, end, frequency;
    int i;

    QueryPerformanceFrequency(&frequency);

    // Warm-up call is not included in the measured time.
    daxpy_asm(n, a, x, y, z);

    QueryPerformanceCounter(&start);
    for (i = 0; i < NUMBER_OF_RUNS; i++) {
        daxpy_asm(n, a, x, y, z);
    }
    QueryPerformanceCounter(&end);

    return (double)(end.QuadPart - start.QuadPart) * 1000.0 /
           (double)frequency.QuadPart / NUMBER_OF_RUNS;
}

// Fill X and Y with repeatable test values.
void initialize_arrays(int n, double* x, double* y)
{
    int i;

    for (i = 0; i < n; i++) {
        x[i] = (double)(i % 100) / 10.0;
        y[i] = (double)((i + 5) % 100) / 10.0;
    }
}

// Check the C output using the formula.
int check_c_result(int n, double a, double* x, double* y, double* z)
{
    int i;
    double expected;
    double difference;

    for (i = 0; i < n; i++) {
        expected = a * x[i] + y[i];
        difference = fabs(expected - z[i]);

        if (difference > 0.0000000001) {
            printf("C result is wrong at index %d\n", i);
            printf("Expected: %.12f, Got: %.12f\n", expected, z[i]);
            return 0;
        }
    }

    return 1;
}



// Compare the assembly output with the C output in small blocks and checks every element without needing another full-size array.
int check_asm_against_c(int n, double a, double* x, double* y)
{
    double* c_block;
    double* asm_block;
    int start;
    int count;
    int i;
    double difference;

    c_block = (double*)malloc(CHECK_BLOCK_SIZE * sizeof(double));
    asm_block = (double*)malloc(CHECK_BLOCK_SIZE * sizeof(double));

    if (c_block == NULL || asm_block == NULL) {
        printf("Could not allocate memory for the correctness check.\n");
        free(c_block);
        free(asm_block);
        return 0;
    }

    for (start = 0; start < n; start += CHECK_BLOCK_SIZE) {
        count = n - start;
        if (count > CHECK_BLOCK_SIZE) {
            count = CHECK_BLOCK_SIZE;
        }

        daxpy_c(count, a, x + start, y + start, c_block);
        daxpy_asm(count, a, x + start, y + start, asm_block);

        for (i = 0; i < count; i++) {
            difference = fabs(c_block[i] - asm_block[i]);
            if (difference > 0.0000000001) {
                printf("Assembly result does not match C at index %d\n", start + i);
                printf("C: %.12f, Assembly: %.12f\n", c_block[i], asm_block[i]);
                free(c_block);
                free(asm_block);
                return 0;
            }
        }
    }

    free(c_block);
    free(asm_block);
    return 1;
}

// Display the first ten values of an array.
void display_first_ten(double* values, int n)
{
    int i;
    int count = (n < 10) ? n : 10;

    for (i = 0; i < count; i++) {
        printf("%.2f ", values[i]);
    }
    printf("\n");
}

// Run both kernels for one vector size.
void run_test(int n, double a)
{
    double* x;
    double* y;
    double* z;
    double c_first_ten[10];
    double asm_first_ten[10];
    double c_time;
    double asm_time;
    int c_correct;
    int asm_correct;
    int i;
    MEMORYSTATUSEX memory_status;
    unsigned long long required_memory;

    // Three full arrays are needed: X, Y, and Z.
    required_memory = (unsigned long long)n * sizeof(double) * 3ULL;

    memory_status.dwLength = sizeof(memory_status);
    if (n == LARGE_VECTOR_SIZE && GlobalMemoryStatusEx(&memory_status)) {
        
        if (memory_status.ullAvailPageFile < required_memory + (512ULL << 20)) {
            printf("Skipping 2^28: not enough available committed memory.\n");
            printf("The three arrays need about 6 GiB plus extra memory for Windows.\n\n");
            return;
        }

        if (memory_status.ullAvailPhys < required_memory) {
            printf("Warning: less than 6 GiB of physical RAM is currently available.\n");
            printf("The 2^28 test may use the pagefile and run very slowly.\n");
            printf("Close other applications before benchmarking if possible.\n\n");
        }
    }

    x = (double*)malloc((size_t)n * sizeof(double));
    y = (double*)malloc((size_t)n * sizeof(double));
    z = (double*)malloc((size_t)n * sizeof(double));

    if (x == NULL || y == NULL || z == NULL) {
        printf("Memory allocation failed for vector size %d.\n\n", n);
        free(x);
        free(y);
        free(z);
        return;
    }

    initialize_arrays(n, x, y);

    // Run C first and keep its first ten results for display.
    daxpy_c(n, a, x, y, z);
    c_correct = check_c_result(n, a, x, y, z);

    for (i = 0; i < 10; i++) {
        c_first_ten[i] = z[i];
    }

    // Time only the C kernel calls.
    c_time = time_c(n, a, x, y, z);

    // Run and time the assembly kernel.
    daxpy_asm(n, a, x, y, z);
    asm_time = time_asm(n, a, x, y, z);

    // Check every assembly element against the C implementation.
    asm_correct = check_asm_against_c(n, a, x, y);

    for (i = 0; i < 10; i++) {
        asm_first_ten[i] = z[i];
    }

    printf("Vector size: %d elements (2^%d)\n", n,
           n == (1 << 20) ? 20 : (n == (1 << 24) ? 24 : 28));
    printf("Number of measured runs per kernel: %d\n\n", NUMBER_OF_RUNS);

    printf("C VERSION\n");
    printf("Average execution time: %.6f ms\n", c_time);
    printf("First 10 elements of Z: ");
    display_first_ten(c_first_ten, n);
    printf("Correctness against formula: %s\n\n", c_correct ? "PASS" : "FAIL");

    printf("x86-64 ASSEMBLY VERSION\n");
    printf("Average execution time: %.6f ms\n", asm_time);
    printf("First 10 elements of Z: ");
    display_first_ten(asm_first_ten, n);
    printf("Correctness against C output (all elements): %s\n",
           asm_correct ? "PASS" : "FAIL");

    if (c_time > 0.0) {
        printf("Assembly speedup compared with C: %.3fx\n", c_time / asm_time);
    }

    printf("----------------------------------------\n\n");

    free(x);
    free(y);
    free(z);
}

int main(void)
{
    double a = 2.0;

    printf("DAXPY KERNEL RESULTS\n");
    printf("Formula: Z[i] = A * X[i] + Y[i]\n");
    printf("Scalar A: %.2f\n", a);
    printf("----------------------------------------\n\n");

    run_test(1 << 20, a);
    run_test(1 << 24, a);
    run_test(LARGE_VECTOR_SIZE, a);

    return 0;
}
