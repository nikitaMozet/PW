#include "matrixfunc.h"

int main(void) {
    static int mat[ARR_MAX * ARR_MAX];
    size_t rows = 0, cols = 0;
    int filled = 0;

    while (1) {
        printf("a   Задать размер матрицы (строки, столбцы)\n");
        printf("b   Заполнить матрицу\n");
        printf("c   Представление матрицы (значения, адреса элементов)\n");
        printf("d   Вычисление среднего арифметического всех элементов матрицы\n");
        printf("e   Определение максимального элемента каждой строки матрицы\n");
        printf("f   Разница между максимальным и минимальным элементами\n");
        printf("g   Выход\n");

        char cmd;
        int res;

        // Проверка выбора функции
        printf("Выберите пункт: ");
        res = scanf("%c", &cmd);
        if (res == EOF) {
            printf("Завершение программы.\n");
            break;
        } else if (res == 0) {
            printf("Неверный ввод\n\n");
            clear_input();
            continue;
        } else if (cmd < 'a' || cmd > 'g') {
            printf("Неверный ввод\n\n");
            clear_input();
            continue;
        }
        clear_input();

        switch (cmd) {
            case 'a': // задать размеры
                size_matrix(mat, &rows, &cols);
                filled = 0;
                break;

            case 'b': // заполнить матрицу значениями
                fill_matrix(mat, rows, cols, &filled);
                break;

            case 'c': // вывести матрицу
                show_matrix(mat, rows, cols, filled);
                break;

            case 'd': {
                if (!filled) {
                    printf("Матрица не заполнена (пункты a и b)\n");
                    break;
                }
                int ok;
                double avg = mat_average(mat, rows, cols, &ok);
                if (!ok) {
                    printf("Ошибка: матрица пуста\n");
                } else {
                    printf("Среднее арифметическое всех элементов: %g\n", avg);
                }
                printf("\n");
                break;
            }

            case 'e': {
                if (!filled) {
                    printf("Матрица не заполнена (пункты a и b)\n");
                    break;
                }
                long rmax[ARR_MAX];
                if (mat_max(mat, rows, cols, rmax) == -1) {
                    printf("Ошибка: некорректные параметры\n");
                    break;
                }
                printf("Максимальные элементы строк:\n");
                {
                    size_t i;
                    for (i = 0; i < rows; ++i) {
                        printf("Строка %u: %ld\n", (unsigned)i, *(rmax + i));
                    }
                }
                printf("\n");
                break;
            }

            case 'f': {
                if (!filled) {
                    printf("Матрица не заполнена (пункты a и b)\n");
                    break;
                }
                int ok;
                long diff = mat_max_min(mat, rows, cols, &ok);
                if (!ok) {
                    printf("Ошибка: матрица пуста\n");
                } else {
                    printf("Разница между максимальным и минимальным элементами: %ld\n", diff);
                }
                printf("\n");
                break;
            }

            case 'g':
                printf("Завершение программы!\n");
                return 0;
        }
    }

    return 0;
}