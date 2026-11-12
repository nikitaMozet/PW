#include <stdio.h>
// var = 12

double f(double a, double b) {
    double res, sum, raz;
    sum = a + b;
    raz = a - b;
    if (raz < 0) { res = (raz * -1) / sum; } else { res = raz / sum; }

    return res;
}

int main(void) {
    double x, y, rez;
    printf("Введите два числа для вычисления функции\n");
    while ((scanf("%lf %lf", &x, &y)) == 2){
        
        rez = f(x, y);
        printf("Результат вычислений: %.4lf\n", rez);
        printf("\n");
        printf("Введите еще два числа для вычисления функции\n");
    }

    return 0;
}
//Y