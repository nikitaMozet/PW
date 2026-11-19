// Седьмой вариант
#include "myarrfunc.h"




int main(void){
    int *arr = NULL; size_t n = 0; int filled = 0;
    while(1) {
        printf("a   Задать размер массива\n");
        printf("b   Заполнить массив\n");
        printf("c   Представление массива (значения, адреса)\n");
        printf("d   Поиск индекса последнего отрицательного элемента массива\n");
        printf("e   Определение количества элементов, кратных введенному числу k\n"); // число k должно быть меньше максимума массива, поэтому для правильного ввода предварительно выводится максимальное значение массива
        printf("f   Вычисление суммы элементов, значения которых выше среднего значения массива\n");
        printf("g   Выход\n");
        printf("Выберите пункт: ");


        
         // текущий размер массива
        char cmd;
        int res;

        
        res = scanf("%c", &cmd); 
        // Проверка выбора функции
        if (res == EOF){
            printf("Завершение программы\n\n");
            break;
        } else if (res == 0) {
            printf("Неверный ввод\n\n");
            clear_input();
            continue;
        } else if (cmd < 'a' || cmd > 'g') {
            printf("Неверный ввод\nНажмите Enter\n");
            clear_input();
            continue;
        }
        clear_input();


        switch (cmd) {
            case 'a': // 'a' => arr [res]; 
                size_arr(&arr, &n);
                filled = 0;
                break;
            case 'b':
                fill_array(arr, n, &filled);
                break;
            case 'c':
                show_array(arr, n, filled);
                break;
            case 'd':
                if (!filled) {
                    printf("Массив не заполнен (пункты a и b)\n");
                    break;
                }
                long idx = last_index(arr, n);
                if (idx == -1) {
                    printf("Отрицательных элементов нет");
                } else {
                    printf("Индекс последнего отрицательного элемента: %ld\n", idx);
                }
                break;
            case 'e':
                if (!filled) {
                    printf("Массив не заполнен (пункты a и b)\n");
                    break;
                }
                printf("Максимальное значение массива: %d\n", arr_max(arr, n));
                printf("Введите число k меньшее максимума: ");
                long k;
                res = read_long(&k);
                if (res == EOF) {
                    printf("Обнаружен конец файла\n");
                    break;
                }
                long count = del_k(arr, n, (int)k);
                if (count == -1) {
                    printf("Ошибка: k должно быть целым числом в диапазоне 1..(максимум - %d)\n", arr_max(arr, n));
                } else {
                    printf("Количество элементов, кратных %ld: %ld\n", k, count);
                }
                break;
            case 'f':
                if (!filled) {
                    printf("Массив не заполнен (пункты a и b)\n");
                    break;
                }
                long sum = sum_up(arr, n);
                printf("Сумма элементов выше среднего значения массива: %ld\n", sum);
                break;
            case 'g':
                printf("Завершение программы\n");
                return 0;
        }   

       
        //clear_input();
        
        printf("\n");
    }
    

    
    printf("\n");
    return 0;
}