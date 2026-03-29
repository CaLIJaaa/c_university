#ifndef VECTOR_H
#define VECTOR_H

#include <stddef.h>

typedef struct {
    size_t size;
    double *data;
} Vector;

Vector vector_create(size_t size);
void vector_free(Vector *v);
int vector_resize(Vector *v, size_t new_size);
int vector_copy(const Vector *src, Vector *dst);
int vector_add(const Vector *a, const Vector *b, Vector *result);
int vector_sub(const Vector *a, const Vector *b, Vector *result);
int vector_scale(const Vector *v, double scalar, Vector *result);
double vector_dot(const Vector *a, const Vector *b, int *ok);
double vector_norm_l2(const Vector *v);

#endif
