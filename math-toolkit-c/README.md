# math-toolkit-c

Учебная библиотека на C по линейной алгебре и базовым численным методам (матан).

Проект сделан модульно и использует динамическую память (`malloc/calloc/realloc/free`).

## Модули

- `vector` - операции с векторами.
- `matrix` - операции с матрицами.
- `solver` - решение СЛАУ методом Гаусса.
- `numerical` - численное дифференцирование и интегрирование.

## Публичные функции

### include/vector.h

- `vector_create`
- `vector_free`
- `vector_resize`
- `vector_copy`
- `vector_add`
- `vector_sub`
- `vector_scale`
- `vector_dot`
- `vector_norm_l2`

### include/matrix.h

- `matrix_create`
- `matrix_free`
- `matrix_set`
- `matrix_get`
- `matrix_copy`
- `matrix_add`
- `matrix_sub`
- `matrix_mul`
- `matrix_transpose`
- `matrix_trace`
- `matrix_det_2x2`
- `matrix_mul_vector`

### include/solver.h

- `solve_linear_system_gauss`

### include/numerical.h

- `numerical_derivative`
- `numerical_integral_trapezoid`


## Структура

```text
math-toolkit-c/
├── include/
│   ├── vector.h
│   ├── matrix.h
│   ├── solver.h
│   └── numerical.h
├── src/
│   ├── vector.c
│   ├── matrix.c
│   ├── solver.c
│   └── numerical.c
├── tests/
│   └── tests.c
├── main.c
├── Makefile
└── README.md
```

## Сборка и запуск

```bash
make
make run
make test
make clean
```
