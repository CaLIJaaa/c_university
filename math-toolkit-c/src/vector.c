#include "../include/vector.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

static int vector_is_valid(const Vector *v) {
    if (v == NULL) {
        return 0;
    }

    if (v->size == 0) {
        return v->data == NULL;
    }

    return v->data != NULL;
}

Vector vector_create(size_t size) {
    Vector v = {0, NULL};

    if (size == 0) {
        return v;
    }

    v.data = (double *)calloc(size, sizeof(double));
    if (v.data == NULL) {
        return v;
    }

    v.size = size;
    return v;
}

void vector_free(Vector *v) {
    if (v == NULL) {
        return;
    }

    free(v->data);
    v->data = NULL;
    v->size = 0;
}

int vector_resize(Vector *v, size_t new_size) {
    size_t old_size;
    double *new_data;

    if (v == NULL) {
        return 0;
    }

    if (new_size == v->size) {
        return 1;
    }

    if (new_size == 0) {
        vector_free(v);
        return 1;
    }

    old_size = v->size;
    new_data = (double *)realloc(v->data, new_size * sizeof(double));
    if (new_data == NULL) {
        return 0;
    }

    if (new_size > old_size) {
        memset(new_data + old_size, 0, (new_size - old_size) * sizeof(double));
    }

    v->data = new_data;
    v->size = new_size;
    return 1;
}

int vector_copy(const Vector *src, Vector *dst) {
    if (!vector_is_valid(src) || dst == NULL) {
        return 0;
    }

    if (!vector_resize(dst, src->size)) {
        return 0;
    }

    if (src->size > 0) {
        memcpy(dst->data, src->data, src->size * sizeof(double));
    }

    return 1;
}

int vector_add(const Vector *a, const Vector *b, Vector *result) {
    size_t i;

    if (!vector_is_valid(a) || !vector_is_valid(b) || !vector_is_valid(result)) {
        return 0;
    }

    if (a->size != b->size || a->size != result->size) {
        return 0;
    }

    for (i = 0; i < a->size; ++i) {
        result->data[i] = a->data[i] + b->data[i];
    }

    return 1;
}

int vector_sub(const Vector *a, const Vector *b, Vector *result) {
    size_t i;

    if (!vector_is_valid(a) || !vector_is_valid(b) || !vector_is_valid(result)) {
        return 0;
    }

    if (a->size != b->size || a->size != result->size) {
        return 0;
    }

    for (i = 0; i < a->size; ++i) {
        result->data[i] = a->data[i] - b->data[i];
    }

    return 1;
}

int vector_scale(const Vector *v, double scalar, Vector *result) {
    size_t i;

    if (!vector_is_valid(v) || !vector_is_valid(result)) {
        return 0;
    }

    if (v->size != result->size) {
        return 0;
    }

    for (i = 0; i < v->size; ++i) {
        result->data[i] = v->data[i] * scalar;
    }

    return 1;
}

double vector_dot(const Vector *a, const Vector *b, int *ok) {
    size_t i;
    double sum = 0.0;

    if (ok != NULL) {
        *ok = 0;
    }

    if (!vector_is_valid(a) || !vector_is_valid(b)) {
        return NAN;
    }

    if (a->size != b->size) {
        return NAN;
    }

    for (i = 0; i < a->size; ++i) {
        sum += a->data[i] * b->data[i];
    }

    if (ok != NULL) {
        *ok = 1;
    }

    return sum;
}

double vector_norm_l2(const Vector *v) {
    int ok = 0;
    double value = vector_dot(v, v, &ok);

    if (!ok) {
        return NAN;
    }

    return sqrt(value);
}
