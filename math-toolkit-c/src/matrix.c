#include "../include/matrix.h"

#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static int matrix_is_valid(const Matrix *m) {
    if (m == NULL) {
        return 0;
    }

    if (m->rows == 0 || m->cols == 0) {
        return m->rows == 0 && m->cols == 0 && m->data == NULL;
    }

    return m->data != NULL;
}

static int vector_is_valid(const Vector *v) {
    if (v == NULL) {
        return 0;
    }

    if (v->size == 0) {
        return v->data == NULL;
    }

    return v->data != NULL;
}

static size_t idx(const Matrix *m, size_t row, size_t col) {
    return row * m->cols + col;
}

Matrix matrix_create(size_t rows, size_t cols) {
    Matrix m = {0, 0, NULL};
    size_t total;

    if (rows == 0 || cols == 0) {
        return m;
    }

    if (cols > SIZE_MAX / rows) {
        return m;
    }

    total = rows * cols;
    m.data = (double *)calloc(total, sizeof(double));
    if (m.data == NULL) {
        return m;
    }

    m.rows = rows;
    m.cols = cols;
    return m;
}

void matrix_free(Matrix *m) {
    if (m == NULL) {
        return;
    }

    free(m->data);
    m->data = NULL;
    m->rows = 0;
    m->cols = 0;
}

int matrix_set(Matrix *m, size_t row, size_t col, double value) {
    if (!matrix_is_valid(m)) {
        return 0;
    }

    if (row >= m->rows || col >= m->cols) {
        return 0;
    }

    m->data[idx(m, row, col)] = value;
    return 1;
}

int matrix_get(const Matrix *m, size_t row, size_t col, double *value) {
    if (!matrix_is_valid(m) || value == NULL) {
        return 0;
    }

    if (row >= m->rows || col >= m->cols) {
        return 0;
    }

    *value = m->data[idx(m, row, col)];
    return 1;
}

int matrix_copy(const Matrix *src, Matrix *dst) {
    size_t total;

    if (!matrix_is_valid(src) || !matrix_is_valid(dst)) {
        return 0;
    }

    if (src->rows != dst->rows || src->cols != dst->cols) {
        return 0;
    }

    total = src->rows * src->cols;
    if (total > 0) {
        memcpy(dst->data, src->data, total * sizeof(double));
    }

    return 1;
}

int matrix_add(const Matrix *a, const Matrix *b, Matrix *result) {
    size_t i;
    size_t total;

    if (!matrix_is_valid(a) || !matrix_is_valid(b) || !matrix_is_valid(result)) {
        return 0;
    }

    if (a->rows != b->rows || a->cols != b->cols) {
        return 0;
    }

    if (a->rows != result->rows || a->cols != result->cols) {
        return 0;
    }

    total = a->rows * a->cols;
    for (i = 0; i < total; ++i) {
        result->data[i] = a->data[i] + b->data[i];
    }

    return 1;
}

int matrix_sub(const Matrix *a, const Matrix *b, Matrix *result) {
    size_t i;
    size_t total;

    if (!matrix_is_valid(a) || !matrix_is_valid(b) || !matrix_is_valid(result)) {
        return 0;
    }

    if (a->rows != b->rows || a->cols != b->cols) {
        return 0;
    }

    if (a->rows != result->rows || a->cols != result->cols) {
        return 0;
    }

    total = a->rows * a->cols;
    for (i = 0; i < total; ++i) {
        result->data[i] = a->data[i] - b->data[i];
    }

    return 1;
}

int matrix_mul(const Matrix *a, const Matrix *b, Matrix *result) {
    size_t i;
    size_t j;
    size_t k;

    if (!matrix_is_valid(a) || !matrix_is_valid(b) || !matrix_is_valid(result)) {
        return 0;
    }

    if (a->cols != b->rows) {
        return 0;
    }

    if (result->rows != a->rows || result->cols != b->cols) {
        return 0;
    }

    for (i = 0; i < result->rows; ++i) {
        for (j = 0; j < result->cols; ++j) {
            double sum = 0.0;
            for (k = 0; k < a->cols; ++k) {
                sum += a->data[idx(a, i, k)] * b->data[idx(b, k, j)];
            }
            result->data[idx(result, i, j)] = sum;
        }
    }

    return 1;
}

int matrix_transpose(const Matrix *m, Matrix *result) {
    size_t i;
    size_t j;

    if (!matrix_is_valid(m) || !matrix_is_valid(result)) {
        return 0;
    }

    if (result->rows != m->cols || result->cols != m->rows) {
        return 0;
    }

    for (i = 0; i < m->rows; ++i) {
        for (j = 0; j < m->cols; ++j) {
            result->data[idx(result, j, i)] = m->data[idx(m, i, j)];
        }
    }

    return 1;
}

double matrix_trace(const Matrix *m, int *ok) {
    size_t i;
    double sum = 0.0;

    if (ok != NULL) {
        *ok = 0;
    }

    if (!matrix_is_valid(m)) {
        return NAN;
    }

    if (m->rows != m->cols) {
        return NAN;
    }

    for (i = 0; i < m->rows; ++i) {
        sum += m->data[idx(m, i, i)];
    }

    if (ok != NULL) {
        *ok = 1;
    }

    return sum;
}

double matrix_det_2x2(const Matrix *m, int *ok) {
    if (ok != NULL) {
        *ok = 0;
    }

    if (!matrix_is_valid(m)) {
        return NAN;
    }

    if (m->rows != 2 || m->cols != 2) {
        return NAN;
    }

    if (ok != NULL) {
        *ok = 1;
    }

    return m->data[idx(m, 0, 0)] * m->data[idx(m, 1, 1)] -
           m->data[idx(m, 0, 1)] * m->data[idx(m, 1, 0)];
}

int matrix_mul_vector(const Matrix *m, const Vector *v, Vector *result) {
    size_t i;
    size_t j;

    if (!matrix_is_valid(m) || !vector_is_valid(v) || !vector_is_valid(result)) {
        return 0;
    }

    if (m->cols != v->size || result->size != m->rows) {
        return 0;
    }

    for (i = 0; i < m->rows; ++i) {
        double sum = 0.0;
        for (j = 0; j < m->cols; ++j) {
            sum += m->data[idx(m, i, j)] * v->data[j];
        }
        result->data[i] = sum;
    }

    return 1;
}
