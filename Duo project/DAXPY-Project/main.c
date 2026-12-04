#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

/* Functions written in C and x86-64 assembly */
void daxpy_c(int n, double a, double* x, double* y, double* z);
void daxpy_asm(int n, double a, double* x, double* y, double* z);

/* Get the average time of the C kernel */
double time_c(int n, double a, double* x, double* y, double* z)
{
    LARGE_INTEGER start, end, frequency;
    int i;

    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);

    for (i = 0; i < 30; i++) {
        daxpy_c(n, a, x, y, z);
    }

    QueryPerformanceCounter(&end);

    return (double)(end.QuadPart - start.QuadPart) * 1000.0 /
           frequency.QuadPart / 30.0;
}

/* Get the average time of the assembly kernel */
double time_asm(int n, double a, double* x, double* y, double* z)
{
    LARGE_INTEGER start, end, frequency;
    int i;

    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);

    for (i = 0; i < 30; i++) {
        daxpy_asm(n, a, x, y, z);
    }

    QueryPerformanceCounter(&end);

    return (double)(end.QuadPart - start.QuadPart) * 1000.0 /
           frequency.QuadPart / 30.0;
}

/* Fill the input arrays with simple test values */
void initialize_arrays(int n, double* x, double* y)
{
    int i;

    for (i = 0; i < n; i++) {
        x[i] = (double)(i % 100) / 10.0;
        y[i] = (double)((i + 5) % 100) / 10.0;
    }
}

/* Check if the result is correct */
int check_result(int n, double a, double* x, double* y, double* z)
{
    int i;
    double answer;

    for (i = 0; i < n; i++) {
        answer = a * x[i] + y[i];

        if (fabs(answer - z[i]) > 0.0000000001) {
            printf("Wrong result at index %d\n", i);
            printf("Expected: %.10f, Got: %.10f\n", answer, z[i]);
            return 0;
        }
    }

    return 1;
}

/* Display the first ten values */
void display_first_ten(double* values, int n)
{
    int i;
    int count = (n < 10) ? n : 10;

    for (i = 0; i < count; i++) {
        printf("%.2f ", values[i]);
    }
    printf("\n");
}

/* Run one test size */
void run_test(int n, double a)
{
    int i;
    double* x;
    double* y;
    double* z;
    double c_result[10];
    double c_time;
    double asm_time;
    int c_correct;
    int asm_correct;
    MEMORYSTATUSEX memory_status;

    /* Check available physical memory before the large test. */
    if (n == (1 << 27)) {
        memory_status.dwLength = sizeof(memory_status);

        if (GlobalMemoryStatusEx(&memory_status)) {
            /* Three arrays need about 3 GiB; keep 1 GiB as extra headroom. */
            if (memory_status.ullAvailPhys < (4ULL * 1024ULL * 1024ULL * 1024ULL)) {
                printf("Large test skipped: not enough available physical memory for 2^27.\n\n");
                return;
            }
        }
    }

    /* Allocate three arrays. Each double uses 8 bytes. */
    x = (double*)malloc((size_t)n * sizeof(double));
    y = (double*)malloc((size_t)n * sizeof(double));
    z = (double*)malloc((size_t)n * sizeof(double));

    if (x == NULL || y == NULL || z == NULL) {
        if (n == (1 << 27)) {
            printf("Large test skipped: not enough available memory for 2^28.\n\n");
        }
        else {
            printf("Not enough memory for n = %d\n\n", n);
        }
        free(x);
        free(y);
        free(z);
        return;
    }

    initialize_arrays(n, x, y);

    /* Run and check the C version */
    daxpy_c(n, a, x, y, z);
    c_correct = check_result(n, a, x, y, z);

    for (i = 0; i < 10 && i < n; i++) {
        c_result[i] = z[i];
    }

    c_time = time_c(n, a, x, y, z);
    c_correct = check_result(n, a, x, y, z) && c_correct;

    /* Run and check the assembly version */
    daxpy_asm(n, a, x, y, z);
    asm_correct = check_result(n, a, x, y, z);
    asm_time = time_asm(n, a, x, y, z);
    asm_correct = check_result(n, a, x, y, z) && asm_correct;

    printf("Vector size: %d (", n);
    if (n == (1 << 20)) {
        printf("2^20)\n");
    }
    else if (n == (1 << 24)) {
        printf("2^24)\n");
    }
    else if (n == (1 << 27)) {
        printf("2^28)\n");
    }
    else {
        printf("unknown size)\n");
    }

    printf("Number of runs: 30\n\n");

    printf("C VERSION\n");
    printf("Average execution time: %.6f ms\n", c_time);
    printf("First 10 elements of Z: ");
    display_first_ten(c_result, n);
    printf("Correctness: %s\n\n", c_correct ? "PASS" : "FAIL");

    printf("x86-64 ASSEMBLY VERSION\n");
    printf("Average execution time: %.6f ms\n", asm_time);
    printf("First 10 elements of Z: ");
    display_first_ten(z, n);
    printf("Correctness: %s\n", asm_correct ? "PASS" : "FAIL");

    printf("----------------------------------------\n");

    free(x);
    free(y);
    free(z);
}

int main(void)
{
    double a = 2.0;

    printf("DAXPY KERNEL RESULTS\n");
    printf("----------------------------------------\n\n");

    /* Use 2^27 as the largest test size for this computer. */
    run_test(1 << 20, a);
    run_test(1 << 24, a);
    run_test(1 << 27, a);

    return 0;
}
