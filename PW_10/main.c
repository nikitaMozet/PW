#include "stringfunc.h"

static int my_streq(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (*a != *b) {
            return 0;
        }

        a++;
        b++;
    }
    return *a == *b;
}


int main(int argc, char *argv[]) {
    int rc;

    // Аргумент не передан вообще
    if (argc < 2) {
        printf("Используйте: ./main <маршрут> [параметр] < input > output\n");
        return 2;
    }

    // Задача 1 параметра не требует: лишний аргумент - ошибка запуска
    if (argc > 2) {
        printf("Ошибка: задача %s не требует параметра\n", argv[1]);
        return 2;
    }

    if (my_streq(argv[1], "1")){
        rc = task_char();
    } else if (my_streq(argv[1], "2/6")) {
        rc = task_digit_sum();   //// доработать второй маршрут
    } else if (my_streq(argv[1], "3/1")){
        rc = task_words();
    } else if (my_streq(argv[1], "4/10")) {
        rc = translit();
    } else {
        printf("Ошибка: маршрут %s не входит в вариант\n", argv[1]);
        return 4;
    }

    if (rc != 0) {
        printf("Ошибка обработки входных данных\n");
        return 1;
    }
    return 0;
}