#define ARR_MAX 100 // максимальное допустимая величина массива
#include "myarrfunc.h" // заголовочный файл

// Функция для отчистки буфера
void clear_input(void){
    int c;
    while ((getchar()) != '\n' && c != EOF) {
        // пропускаем символы 
    }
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


// Пункт a: задать размер массива
void size_arr(int **arr, size_t *n) {
    size_t new_size;
    printf("Задайте размер массива: ");
    int res = read_size(&new_size);
    
    if (res == EOF) {
        printf("\nОбнаружен конец файла\n");
        return;
    }
    if (res == 0) {
        printf("Неверный ввод\n");
        return;
    }
    free(*arr);
    *arr = malloc(new_size * sizeof(int));
    if (*arr == NULL){
        printf("Ошибка выделения памяти\n");
        *n = 0;
        return;
    }
    *n = new_size;
    printf("Размер массива задан: %u\n", (unsigned)*n);
}


/* Пункт b: заполнить массив (вручную или случайными числами). */
void fill_array(int *arr, size_t n, int *filled) {

    if (arr == NULL || n == 0) {
        printf("Сначала задайте размер массива!\n");
        return;
    }
    printf("Как заполнить массив: 1 - вручную | 2 - рандомно: ");
    long mode;
    int res = read_long(&mode);
    if (res == EOF) {
        printf("\nОбнаружен конец файла\n");
        return;
    }
    if (res == 0 || (mode != 1 && mode != 2)) {
        printf("Неверный ввод\n");
        return;
    }

    if (mode == 1) {
        size_t i;
        printf("Введите %u целых числел: ", (unsigned)n);
        for (i = 0; i < n; ++i) {
            long v;
            res = read_long(&v);
            if (res == EOF) {
                printf("Обнаружен конец файла, заполнение прервано!");
                return;
            }
            if (res == 0) {
                printf("Неверный ввод, повторите элемент %u", (unsigned)(i + 1));
                --i; // повторный ввод текущего элемента
                continue;
            }
            arr[i] = (int)v;

        }
    } else {
        size_t i;
        for (i = 0; i < n; ++i) {
            arr[i] = rand() % 201 - 100; // значения от -100 до 100 
            printf("Maссив заполнен случайными символами от -100 до 100\n");
            // может не стработать без srand();
        }
    }
    printf("Значение записаны в массив\n");
    *filled = 1;
}

/* Пункт c: значения и адреса элементов */
void show_array(const int *arr, size_t n, int filled) {
    if (!filled) {
        printf("Массив не заполнен!\n(выполните пункты a и b)\n");
        return;
    }
    printf("\nИндекс   |    Значение|  Адрес\n");
    printf("---------+------------+---------------\n");
    size_t i;
    for (i = 0; i < n; ++i) {
        // доступ через указательную арифметику: *(arr + i) 
        printf("%8u | %10d | %p\n", (unsigned)i, *(arr + i), (const void *)(arr + i));
    }
}


/*
 * Вариант 7: функции 9, 14, 30.
 *
 * Каждая функция принимает указатель на начало массива и его размер.
 * Обход элементов выполнен через указательную арифметику.
 * Возвращаемое значение - результат либо код ошибки (-1),
 * если требуемый элемент не найден или параметр некорректен.
 */


/* Пункт  d: Поиск индекса последнего отрицательного элемента массива
 9. Индекс последнего отрицательного элемента массива.
 * Возвращает индекс или -1, если отрицательных элементов нет. */
long last_index(const int *arrptr, size_t n) {
    // Идём с конца массива, пока указатель не вернётся к началу
    const int *p = arrptr + n;
    while (p-- > arrptr) {
        if (*p < 0){
            return (long)(p - arrptr); // индекс через разность указателей
        }
    }
    return -1;
}

/* Пункт e: Определение количества элементов, кратных введенному числу k; число k должно
 быть меньше максимума массива, поэтому для правильного ввода предварительно
 выводится максимальное значение массива 
 14. Количество элементов, кратных числу k.
 * Число k должно быть положительным и меньше максимума массива,
 * иначе возвращает -1 (ошибка ввода). */

int arr_max(const int *arr, size_t n) {
    int max = *arr;
    for (const int *p = arr + 1; p < arr + n; ++p) {
        if (*p > max) {
            max = *p;
        }
    }
    return max;
}


long del_k(const int *arrptr, size_t n, int k) {
    // Находим максимум массива (нужен для проверки корректности k)
    int max = *arrptr;
    for (const int *p = arrptr + 1; p < arrptr + n; ++p) {
        if (*p > max) {
            max = *p;
        }
    }


    // k должен быть положительным и строго меньше максимума
    if (k < 1 || k>= max) {
        return -1;
    }

    long count = 0;
    for (const int *p = arrptr; p < arrptr + n; ++p) {
        if (*p % k == 0) {
            ++count;
        }
    }
    return count;
}

/* Пнункт f: Вычисление суммы элементов, значения которых выше среднего значения массива
  30. Сумма элементов, значения которых выше среднего значения массива. 
 */
long sum_up(const int *arrptr, size_t n) {
    // Считаем общую сумму, чтобы найти среднее
    long total_sum = 0;
    for (const int *p = arrptr; p < arrptr + n; ++p) {
        total_sum += *p;
    }

    // Складываем элементы, строго большие среднего
    double medium = (double)total_sum / (double)n;
    long sum = 0;
    for (const int *p = arrptr; p < arrptr + n; ++p) {
        if (*p > medium) {
            sum += *p;
        }
    }
    return sum;
}