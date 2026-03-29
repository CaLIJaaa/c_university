#include "../include/numerical.h"

#include <math.h>

double numerical_derivative(UnaryFunction f, double x, double h, int *ok) {
    if (ok != NULL) {
        *ok = 0;
    }

    if (f == NULL || h <= 0.0) {
        return NAN;
    }

    if (ok != NULL) {
        *ok = 1;
    }

    return (f(x + h) - f(x - h)) / (2.0 * h);
}

double numerical_integral_trapezoid(UnaryFunction f, double a, double b, size_t steps, int *ok) {
    size_t i;
    double h;
    double sum;

    if (ok != NULL) {
        *ok = 0;
    }

    if (f == NULL || steps == 0) {
        return NAN;
    }

    if (a == b) {
        if (ok != NULL) {
            *ok = 1;
        }
        return 0.0;
    }

    h = (b - a) / (double)steps;
    sum = 0.5 * (f(a) + f(b));

    for (i = 1; i < steps; ++i) {
        sum += f(a + i * h);
    }

    if (ok != NULL) {
        *ok = 1;
    }

    return sum * h;
}
