#ifndef NUMERICAL_H
#define NUMERICAL_H

#include <stddef.h>

typedef double (*UnaryFunction)(double x);

double numerical_derivative(UnaryFunction f, double x, double h, int *ok);
double numerical_integral_trapezoid(UnaryFunction f, double a, double b, size_t steps, int *ok);

#endif
