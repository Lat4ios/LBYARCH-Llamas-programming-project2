// C version of the DAXPY kernel.
void daxpy_c(int n, double a, double* x, double* y, double* z)
{
    int i;

    for (i = 0; i < n; i++) {
        z[i] = a * x[i] + y[i];
    }
}
