#ifndef MATRIX_H
#define MATRIX_H

#include <stddef.h>

#include "vector.h"

typedef struct {
    size_t rows;
    size_t cols;
    double *data;
} Matrix;

Matrix matrix_create(size_t rows, size_t cols);
void matrix_free(Matrix *m);
int matrix_set(Matrix *m, size_t row, size_t col, double value);
int matrix_get(const Matrix *m, size_t row, size_t col, double *value);
int matrix_copy(const Matrix *src, Matrix *dst);
int matrix_add(const Matrix *a, const Matrix *b, Matrix *result);
int matrix_sub(const Matrix *a, const Matrix *b, Matrix *result);
int matrix_mul(const Matrix *a, const Matrix *b, Matrix *result);
int matrix_transpose(const Matrix *m, Matrix *result);
double matrix_trace(const Matrix *m, int *ok);
double matrix_det_2x2(const Matrix *m, int *ok);
int matrix_mul_vector(const Matrix *m, const Vector *v, Vector *result);

#endif
