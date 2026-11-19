#include <stdio.h>
#include <stdlib.h>
#include <stddef.h> 
/* Очистка входного буфера (пропуск символов до конца строки) */
void clear_input(void);

/* Чтение целого числа со строки ввода:
 * 1 - прочитано, 0 - неверный ввод, EOF - конец файла */
int read_long(long *value);

/* Ввод размера массива: целое число от 1 до ARR_MAX */
int read_size(size_t *size);

/* Пункт a: задать размер массива */
void size_arr(int **arr, size_t *n);

/* Пункт b: заполнить массив (вручную или случайными числами).
 * filled - флаг, что массив заполнен */
void fill_array(int *arr, size_t n, int *filled);

/* Пункт c: вывод значений и адресов элементов массива */
void show_array(const int *arr, size_t n, int filled);

/* Пункт d (задание 9): индекс последнего отрицательного элемента массива.
 * Возвращает индекс или -1, если отрицательных элементов нет */
long last_index(const int *arrptr, size_t n);

/* Пункт e (задание 14): количество элементов, кратных числу k.
 * k должен быть положительным и строго меньше максимума массива.
 * Возвращает количество или -1 при некорректном k */
int arr_max(const int *arr, size_t n);
long del_k(const int *arrptr, size_t n, int k);

/* Пункт f (задание 30): сумма элементов, значения которых
 * выше среднего значения массива */
long sum_up(const int *arrptr, size_t n);

