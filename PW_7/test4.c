#include <stdio.h>
#include <ctype.h>
// var = 18
void mod(int *q,int *w) {
    int x = *q;
    int y = *w;

    if (x >= y) {
        *q = x % y;
        *w = x % y;
    } else {
        *q = y % x;
        *w = y % x;
    }
}

int main(void) {
    int a, b;

    printf("Введите два числа: ");
    while ((scanf("%d %d", &a, &b)) == 2){
        mod(&a, &b);
        printf("Результаты переменных после выхода: %d %d\n\n", a, b);
        printf("Введите еще два числа: ");

    }
    return 0;
}
//Y