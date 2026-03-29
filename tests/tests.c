#include <math.h>
#include <stdio.h>

#include "../include/matrix.h"
#include "../include/numerical.h"
#include "../include/solver.h"
#include "../include/vector.h"

#define EPS 1e-6

static int tests_run = 0;
static int tests_failed = 0;

static int nearly_equal(double a, double b) {
    return fabs(a - b) < EPS;
}

static void expect_true(const char *name, int condition) {
    ++tests_run;
    if (condition) {
        printf("[PASS] %s\n", name);
        return;
    }

    ++tests_failed;
    printf("[FAIL] %s\n", name);
}

static void test_vector_add(void) {
    Vector a = vector_create(3);
    Vector b = vector_create(3);
    Vector r = vector_create(3);

    a.data[0] = 1.0;
    a.data[1] = 2.0;
    a.data[2] = 3.0;

    b.data[0] = 4.0;
    b.data[1] = 5.0;
    b.data[2] = 6.0;

    expect_true("vector_add return", vector_add(&a, &b, &r));
    expect_true("vector_add values",
                nearly_equal(r.data[0], 5.0) &&
                    nearly_equal(r.data[1], 7.0) &&
                    nearly_equal(r.data[2], 9.0));

    vector_free(&a);
    vector_free(&b);
    vector_free(&r);
}

static void test_vector_sub(void) {
    Vector a = vector_create(3);
    Vector b = vector_create(3);
    Vector r = vector_create(3);

    a.data[0] = 7.0;
    a.data[1] = 8.0;
    a.data[2] = 9.0;

    b.data[0] = 1.0;
    b.data[1] = 2.0;
    b.data[2] = 3.0;

    expect_true("vector_sub return", vector_sub(&a, &b, &r));
    expect_true("vector_sub values",
                nearly_equal(r.data[0], 6.0) &&
                    nearly_equal(r.data[1], 6.0) &&
                    nearly_equal(r.data[2], 6.0));

    vector_free(&a);
    vector_free(&b);
    vector_free(&r);
}

static void test_vector_scale(void) {
    Vector a = vector_create(3);
    Vector r = vector_create(3);

    a.data[0] = 1.0;
    a.data[1] = -2.0;
    a.data[2] = 3.0;

    expect_true("vector_scale return", vector_scale(&a, 2.5, &r));
    expect_true("vector_scale values",
                nearly_equal(r.data[0], 2.5) &&
                    nearly_equal(r.data[1], -5.0) &&
                    nearly_equal(r.data[2], 7.5));

    vector_free(&a);
    vector_free(&r);
}

static void test_vector_dot_and_norm(void) {
    Vector a = vector_create(3);
    Vector b = vector_create(3);
    Vector n = vector_create(2);
    int ok = 0;
    double value = 0.0;

    a.data[0] = 1.0;
    a.data[1] = 2.0;
    a.data[2] = 3.0;

    b.data[0] = 4.0;
    b.data[1] = 5.0;
    b.data[2] = 6.0;

    value = vector_dot(&a, &b, &ok);
    expect_true("vector_dot return", ok);
    expect_true("vector_dot value", nearly_equal(value, 32.0));

    n.data[0] = 3.0;
    n.data[1] = 4.0;
    value = vector_norm_l2(&n);
    expect_true("vector_norm_l2 value", nearly_equal(value, 5.0));

    vector_free(&a);
    vector_free(&b);
    vector_free(&n);
}

static void test_vector_resize_and_copy(void) {
    Vector a = vector_create(2);
    Vector copy = {0, NULL};

    a.data[0] = 10.0;
    a.data[1] = 20.0;

    expect_true("vector_resize return", vector_resize(&a, 4));
    expect_true("vector_resize old data",
                nearly_equal(a.data[0], 10.0) &&
                    nearly_equal(a.data[1], 20.0));
    expect_true("vector_resize new data is zero",
                nearly_equal(a.data[2], 0.0) &&
                    nearly_equal(a.data[3], 0.0));

    expect_true("vector_copy return", vector_copy(&a, &copy));
    expect_true("vector_copy values",
                copy.size == 4 &&
                    nearly_equal(copy.data[0], 10.0) &&
                    nearly_equal(copy.data[1], 20.0));

    vector_free(&a);
    vector_free(&copy);
}

static void test_matrix_set_get_add_sub(void) {
    Matrix a = matrix_create(2, 2);
    Matrix b = matrix_create(2, 2);
    Matrix add = matrix_create(2, 2);
    Matrix sub = matrix_create(2, 2);
    double value = 0.0;

    matrix_set(&a, 0, 0, 1.0);
    matrix_set(&a, 0, 1, 2.0);
    matrix_set(&a, 1, 0, 3.0);
    matrix_set(&a, 1, 1, 4.0);

    matrix_set(&b, 0, 0, 5.0);
    matrix_set(&b, 0, 1, 6.0);
    matrix_set(&b, 1, 0, 7.0);
    matrix_set(&b, 1, 1, 8.0);

    expect_true("matrix_get return", matrix_get(&a, 1, 1, &value));
    expect_true("matrix_get value", nearly_equal(value, 4.0));

    expect_true("matrix_add return", matrix_add(&a, &b, &add));
    expect_true("matrix_add values",
                nearly_equal(add.data[0], 6.0) &&
                    nearly_equal(add.data[1], 8.0) &&
                    nearly_equal(add.data[2], 10.0) &&
                    nearly_equal(add.data[3], 12.0));

    expect_true("matrix_sub return", matrix_sub(&b, &a, &sub));
    expect_true("matrix_sub values",
                nearly_equal(sub.data[0], 4.0) &&
                    nearly_equal(sub.data[1], 4.0) &&
                    nearly_equal(sub.data[2], 4.0) &&
                    nearly_equal(sub.data[3], 4.0));

    matrix_free(&a);
    matrix_free(&b);
    matrix_free(&add);
    matrix_free(&sub);
}

static void test_matrix_mul(void) {
    Matrix a = matrix_create(2, 2);
    Matrix b = matrix_create(2, 2);
    Matrix r = matrix_create(2, 2);

    matrix_set(&a, 0, 0, 1.0);
    matrix_set(&a, 0, 1, 2.0);
    matrix_set(&a, 1, 0, 3.0);
    matrix_set(&a, 1, 1, 4.0);

    matrix_set(&b, 0, 0, 2.0);
    matrix_set(&b, 0, 1, 0.0);
    matrix_set(&b, 1, 0, 1.0);
    matrix_set(&b, 1, 1, 2.0);

    expect_true("matrix_mul return", matrix_mul(&a, &b, &r));
    expect_true("matrix_mul values",
                nearly_equal(r.data[0], 4.0) &&
                    nearly_equal(r.data[1], 4.0) &&
                    nearly_equal(r.data[2], 10.0) &&
                    nearly_equal(r.data[3], 8.0));

    matrix_free(&a);
    matrix_free(&b);
    matrix_free(&r);
}

static void test_matrix_transpose_trace_det(void) {
    Matrix a = matrix_create(2, 2);
    Matrix t = matrix_create(2, 2);
    int ok = 0;
    double value = 0.0;

    matrix_set(&a, 0, 0, 4.0);
    matrix_set(&a, 0, 1, 7.0);
    matrix_set(&a, 1, 0, 2.0);
    matrix_set(&a, 1, 1, 6.0);

    expect_true("matrix_transpose return", matrix_transpose(&a, &t));
    expect_true("matrix_transpose values",
                nearly_equal(t.data[0], 4.0) &&
                    nearly_equal(t.data[1], 2.0) &&
                    nearly_equal(t.data[2], 7.0) &&
                    nearly_equal(t.data[3], 6.0));

    value = matrix_trace(&a, &ok);
    expect_true("matrix_trace return", ok);
    expect_true("matrix_trace value", nearly_equal(value, 10.0));

    value = matrix_det_2x2(&a, &ok);
    expect_true("matrix_det_2x2 return", ok);
    expect_true("matrix_det_2x2 value", nearly_equal(value, 10.0));

    matrix_free(&a);
    matrix_free(&t);
}

static void test_matrix_vector_mul(void) {
    Matrix a = matrix_create(2, 3);
    Vector v = vector_create(3);
    Vector r = vector_create(2);

    matrix_set(&a, 0, 0, 1.0);
    matrix_set(&a, 0, 1, 2.0);
    matrix_set(&a, 0, 2, 3.0);
    matrix_set(&a, 1, 0, 4.0);
    matrix_set(&a, 1, 1, 5.0);
    matrix_set(&a, 1, 2, 6.0);

    v.data[0] = 1.0;
    v.data[1] = 0.0;
    v.data[2] = -1.0;

    expect_true("matrix_mul_vector return", matrix_mul_vector(&a, &v, &r));
    expect_true("matrix_mul_vector values",
                nearly_equal(r.data[0], -2.0) &&
                    nearly_equal(r.data[1], -2.0));

    matrix_free(&a);
    vector_free(&v);
    vector_free(&r);
}

static void test_solve_linear_system_gauss(void) {
    Matrix a = matrix_create(2, 2);
    Vector b = vector_create(2);
    Vector x = vector_create(2);

    matrix_set(&a, 0, 0, 2.0);
    matrix_set(&a, 0, 1, 1.0);
    matrix_set(&a, 1, 0, 1.0);
    matrix_set(&a, 1, 1, 3.0);

    b.data[0] = 5.0;
    b.data[1] = 6.0;

    expect_true("solve_linear_system_gauss return", solve_linear_system_gauss(&a, &b, &x));
    expect_true("solve_linear_system_gauss values",
                nearly_equal(x.data[0], 1.8) &&
                    nearly_equal(x.data[1], 1.4));

    matrix_free(&a);
    vector_free(&b);
    vector_free(&x);
}

static double f_sin(double x) {
    return sin(x);
}

static double f_square(double x) {
    return x * x;
}

static void test_numerical_derivative(void) {
    int ok = 0;
    double value = numerical_derivative(f_sin, 0.0, 1e-5, &ok);

    expect_true("numerical_derivative return", ok);
    expect_true("numerical_derivative value", nearly_equal(value, 1.0));
}

static void test_numerical_integral_trapezoid(void) {
    int ok = 0;
    double value = numerical_integral_trapezoid(f_square, 0.0, 1.0, 2000, &ok);

    expect_true("numerical_integral_trapezoid return", ok);
    expect_true("numerical_integral_trapezoid value", nearly_equal(value, 1.0 / 3.0));
}

int main(void) {
    printf("Running math-toolkit-c tests...\n\n");

    test_vector_add();
    test_vector_sub();
    test_vector_scale();
    test_vector_dot_and_norm();
    test_vector_resize_and_copy();
    test_matrix_set_get_add_sub();
    test_matrix_mul();
    test_matrix_transpose_trace_det();
    test_matrix_vector_mul();
    test_solve_linear_system_gauss();
    test_numerical_derivative();
    test_numerical_integral_trapezoid();

    printf("\nTests run: %d\n", tests_run);
    printf("Failures:  %d\n", tests_failed);

    return tests_failed == 0 ? 0 : 1;
}
