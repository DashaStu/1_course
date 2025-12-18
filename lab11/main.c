#include <stdio.h>
#include <math.h>
#include <float.h>

double f_builtin(double x) {
    return (1.0 - x * x / 2.0) * cos(x) - (x / 2.0) * sin(x);
}

double f_taylor(double x, double tol, int *terms_used) {

    double sum = 0.0;
    double term = 1.0;
    int n = 0;
    sum += term;
    *terms_used = 1;

    while (fabs(term) > tol) {
        n++;

        term *= (-x * x) / ( (2.0 * n) * (2.0 * n - 1.0) );

        double num_prev = 2.0 * (n-1) * (n-1) + 1.0;
        double num_cur  = 2.0 * n * n + 1.0;
        term *= num_cur / num_prev;

        sum += term;
        (*terms_used)++;
        if (*terms_used > 1000) break;
    }

    return sum;
}

int main(void) {
    double a = 0.1;
    double b = 0.6;
    int N = 10;
    double k = 1e8;

    double eps = DBL_EPSILON;
    double tol = k * eps;

    double h = (b - a) / N;

    printf("x\t\tTay(x)\t\t\tf(x)\t\t|Tay-f|\t\tterms\n");
    for (int i = 0; i <= N; ++i) {
        double x = a + i * h;
        int terms = 0;
        double tval = f_taylor(x, tol, &terms);
        double fval = f_builtin(x);
        double diff = fabs(tval - fval);
        printf("% .6f\t% .10e\t% .10e\t% .3e\t%d\n",
               x, tval, fval, diff, terms);
    }

    return 0;
}
