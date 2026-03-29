#include "../include/solver.h"

#include <math.h>
#include <stdlib.h>

static int matrix_is_valid(const Matrix *m) {
    if (m == NULL) {
        return 0;
    }

    return m->rows > 0 && m->cols > 0 && m->data != NULL;
}

static int vector_is_valid(const Vector *v) {
    if (v == NULL) {
        return 0;
    }

    return v->size > 0 && v->data != NULL;
}

int solve_linear_system_gauss(const Matrix *A, const Vector *b, Vector *x) {
    const double eps = 1e-12;
    size_t n;
    size_t i;
    size_t j;
    size_t k;
    size_t stride;
    double *aug;

    if (!matrix_is_valid(A) || !vector_is_valid(b) || !vector_is_valid(x)) {
        return 0;
    }

    if (A->rows != A->cols) {
        return 0;
    }

    n = A->rows;

    if (b->size != n || x->size != n) {
        return 0;
    }

    stride = n + 1;
    aug = (double *)calloc(n * stride, sizeof(double));
    if (aug == NULL) {
        return 0;
    }

    for (i = 0; i < n; ++i) {
        for (j = 0; j < n; ++j) {
            aug[i * stride + j] = A->data[i * A->cols + j];
        }
        aug[i * stride + n] = b->data[i];
    }

    for (k = 0; k < n; ++k) {
        size_t pivot_row = k;
        double max_val = fabs(aug[k * stride + k]);

        for (i = k + 1; i < n; ++i) {
            double current = fabs(aug[i * stride + k]);
            if (current > max_val) {
                max_val = current;
                pivot_row = i;
            }
        }

        if (max_val < eps) {
            free(aug);
            return 0;
        }

        if (pivot_row != k) {
            for (j = k; j <= n; ++j) {
                double tmp = aug[k * stride + j];
                aug[k * stride + j] = aug[pivot_row * stride + j];
                aug[pivot_row * stride + j] = tmp;
            }
        }

        for (i = k + 1; i < n; ++i) {
            double factor = aug[i * stride + k] / aug[k * stride + k];
            aug[i * stride + k] = 0.0;
            for (j = k + 1; j <= n; ++j) {
                aug[i * stride + j] -= factor * aug[k * stride + j];
            }
        }
    }

    for (i = n; i-- > 0;) {
        double sum = aug[i * stride + n];
        double diag = aug[i * stride + i];

        if (fabs(diag) < eps) {
            free(aug);
            return 0;
        }

        for (j = i + 1; j < n; ++j) {
            sum -= aug[i * stride + j] * x->data[j];
        }

        x->data[i] = sum / diag;
    }

    free(aug);
    return 1;
}
