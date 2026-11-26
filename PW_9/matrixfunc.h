#ifndef MATRIXFUNC_H
#define MATRIXFUNC_H

#include <stdio.h>
#include <stdlib.h>

void clear_input();

void size_matrix(int **mat, size_t *rows, size_t *cols);
void fill_matrix(int *mat, size_t rows, size_t cols, int *filled);
void show_matrix(int *mat, size_t rows, size_t cols, int filled);

//6
double mat_average(const int *matptr, size_t rows, size_t cols, int *ok);

//11
int mat_max(const int *matptr, size_t rows, size_t cols, long *buf);

//30
long mat_max_min(const int *matptr, size_t rows, size_t cols, int *ok);

#endif // MATRIXFUNC_H 