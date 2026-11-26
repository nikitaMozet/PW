#include "matrixfunc.h"
#define ARR_MAX 100


// Функция для отчистки буфера
void clear_input(void){
    int ch;
    while ((getchar()) != '\n' && ch != EOF);
}

/*
  Читает целое число со строчки ввода
  Возвращает 1 - прочитано, 0 - неверный ввод, EOF - конец файла
 */
int read_long (long *value) {
    
    int res = scanf("%ld", value);
    if (res == EOF){
        return EOF;
    }
    if (res == 0) {
        clear_input();
        return 0;
    }
    clear_input();
    return 1;
}

// Ввод размера массива: целое число 
int read_size(size_t *size) {
    long v;
    int res = read_long(&v);
    if (res != 1) {
        return res; // 0 неверный ввод или EOF
    }
    if (v < 1 || v > (unsigned)ARR_MAX) {
        printf("Размер должен быть (от 1 до %u) ", ARR_MAX);
        return 0;
    }
    *size = (size_t)v;
    return 1;
}

// Пункт a: задать размер матрицы (строки, столбцы) 
void size_matrix(int **mat, size_t *rows, size_t *cols) {
    size_t r, c;
    printf("Задайте количество строк (от 1 до %u): ", ARR_MAX);
    int res = read_size(&r);
    if (res == EOF) { printf("\nОбнаружен конец файла\n"); return; }
    if (res == 0)   { printf("Неверный ввод\n"); return; }

    printf("Задайте количество столбцов (от 1 до %u): ", ARR_MAX);
    res = read_size(&c);
    if (res == EOF) { printf("\nОбнаружен конец файла\n"); return; }
    if (res == 0)   { printf("Неверный ввод\n"); return; }

    free(*mat);
    *mat = malloc(r * c * sizeof(int));
    if (*mat == NULL) {
        printf("Память пуста");
        *rows = 0; *cols = 0;
        return;
    }
    *rows = r;
    *cols = c;
    printf("Размер матрицы задан: %u x %u\n\n", (unsigned)r, (unsigned)c);
}

// Пункт b: заполнить матрицу вручную
void fill_matrix(int *mat, size_t rows, size_t cols, int *filled) {
    if (mat == NULL || rows == 0 || cols == 0) {
        printf("Сначала заполните матрицу => пункт a");
        return;
    }
    size_t i, j;
    for (i = 0; i < rows; ++i) {
        for (j = 0; j < cols; ++j) {
            printf("Введите значения: ");
            long v;
            int res = read_long(&v);
            if (res == EOF) {
                printf("Обнаружен конец файла, заполнение прервано!\n");
                return;
            }
            if (res == 0) {
                printf("Неверный ввод, повторите элемент [%u][%u]\n", (unsigned)(i + 1), (unsigned)(j + 1));
                continue;
            }
            *(mat + i * cols + j) = (int)v;
        }
    }
    printf("Значения записаны в матрицу!\n");
    *filled = 1;
}

void show_matrix(int *mat, size_t rows, size_t cols, int filled){
    if (!filled) {
        printf("Матрица не заполнена!\n(выполните пункты a и b)\n");
        return;
    }
    printf("\nСтрока  | Столбец |   Значение | Адрес\n");
    printf("--------+---------+------------+---------------\n");
    size_t i, j;
    for (i = 0; i < rows; ++i) {
        for (j = 0; j < cols; ++j) {
            /* доступ через указательную арифметику: *(mat + i * cols + j) */
            printf("%7u | %7u | %10d | %p\n",
                   (unsigned)i, (unsigned)j,
                   *(mat + i * cols + j),
                   (const void *)(mat + i * cols + j));
        }
    }

    printf("\n Представление матрицы \n");
    //size_t i, j;
    for (i = 0; i < rows; ++i) {
        for (j = 0; j < cols; ++j) {
            printf("%6d", *(mat + i * cols + j));
        }
        printf("\n"); 
    }
    printf("\n");
}

// Седьмой вариант 6 , 11 , 30

// Пункт d: вычисление среднего арифметического всех элементов матрицы
double mat_average(const int *matptr, size_t rows, size_t cols, int *ok) {
    if (matptr == NULL || rows == 0 || cols == 0) {
        *ok = 0; // сигнал наверх: считать нечего
        return 0.0;
    }
    long total = 0;
    const int *p = matptr;
    const int *end = matptr + rows * cols;
    for (; p < end; ++p) {
        total += *p; // сумма всех элементов подряд 
    }
    *ok = 1;
    return (double)total / (double)(rows * cols);
}

// Пункт e: определение максимального элемента каждой строки матрицы
int mat_max(const int *matptr, size_t rows, size_t cols, long *buf) {
    if (matptr == NULL || rows == 0 || cols == 0 || buf == NULL) {
        return -1; // некорректные параметры 
    }
    const int *row = matptr;   // указатель на начало текущей строки
    size_t i, j;
    for (i = 0; i < rows; ++i) {
        // первый элемент строки — начальное значение максимума
        long max = *row;
        const int *p = row + 1;
        const int *end = row + cols;
        for (; p < end; ++p) {
            if (*p > max) {
                max = *p;
            }
        }
        *(buf + i) = max;      // результат строки i — в buf[i] 
        row += cols;           // переход к началу следующей строки 
    }
    return 0;
}

// Пункт f: вычисление разницы между максимальным и минимальным
long mat_max_min(const int *matptr, size_t rows, size_t cols, int *ok) {
    if (matptr == NULL || rows == 0 || cols == 0) {
        *ok = 0;               // сигнал наверх - считать нечего
        return 0;
    }
    // Первый элемент задаёт стартовые и max, и min 
    const int *p = matptr;
    long max = *p;
    long min = *p;
    const int *end = matptr + rows * cols;
    ++p;

    while (p < end) {
        if (*p > max) {
            max = *p;
        }
        if (*p < min) {
            min = *p;
        }
        ++p;
    }

    *ok = 1;
    return max - min;
}