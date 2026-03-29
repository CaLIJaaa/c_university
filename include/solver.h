#ifndef SOLVER_H
#define SOLVER_H

#include "matrix.h"
#include "vector.h"

int solve_linear_system_gauss(const Matrix *A, const Vector *b, Vector *x);

#endif
