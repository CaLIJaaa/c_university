#include <stdio.h>

#include "include/matrix.h"
#include "include/numerical.h"
#include "include/solver.h"
#include "include/vector.h"

static double demo_function(double x) {
    return x * x;
}

int main(void) {
    Vector a = vector_create(3);
    Vector b = vector_create(3);
    Vector c = vector_create(3);

    Matrix m = matrix_create(2, 2);
    Matrix mt = matrix_create(2, 2);
    Vector rhs = vector_create(2);
    Vector x = vector_create(2);

    int ok = 0;
    double value = 0.0;

    if (!a.data || !b.data || !c.data || !m.data || !mt.data || !rhs.data || !x.data) {
        printf("Allocation error.\n");
        vector_free(&a);
        vector_free(&b);
        vector_free(&c);
        matrix_free(&m);
        matrix_free(&mt);
        vector_free(&rhs);
        vector_free(&x);
        return 1;
    }

    a.data[0] = 1.0;
    a.data[1] = 2.0;
    a.data[2] = 3.0;

    b.data[0] = 4.0;
    b.data[1] = 5.0;
    b.data[2] = 6.0;

    if (vector_add(&a, &b, &c)) {
        printf("Vector add result: [%.1f, %.1f, %.1f]\n", c.data[0], c.data[1], c.data[2]);
    }

    if (matrix_set(&m, 0, 0, 2.0) &&
        matrix_set(&m, 0, 1, 1.0) &&
        matrix_set(&m, 1, 0, 1.0) &&
        matrix_set(&m, 1, 1, 3.0) &&
        matrix_transpose(&m, &mt)) {
        matrix_get(&mt, 0, 1, &value);
        printf("Transpose[0][1] = %.1f\n", value);
    }

    rhs.data[0] = 5.0;
    rhs.data[1] = 6.0;

    if (solve_linear_system_gauss(&m, &rhs, &x)) {
        printf("SLAE solution: x = [%.3f, %.3f]\n", x.data[0], x.data[1]);
    }

    value = numerical_derivative(demo_function, 2.0, 1e-5, &ok);
    if (ok) {
        printf("Derivative of x^2 at x=2: %.4f\n", value);
    }

    value = numerical_integral_trapezoid(demo_function, 0.0, 1.0, 1000, &ok);
    if (ok) {
        printf("Integral of x^2 on [0,1]: %.6f\n", value);
    }

    vector_free(&a);
    vector_free(&b);
    vector_free(&c);
    matrix_free(&m);
    matrix_free(&mt);
    vector_free(&rhs);
    vector_free(&x);

    return 0;
}
