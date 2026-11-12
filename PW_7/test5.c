#include <stdio.h>
// var = 22
long rev(long n, long rew) {
        if (n == 0) { return rew; }
        return rev(n / 10, rew * 10 + n % 10);
    }

long inter(long n) {
    long rev = 0;
    while (n != 0) {
        rev = rev * 10 + n % 10;
        n /= 10;
    }
    return rev; 
}

int main(void) {
    long n, r;

    printf("Введите число для выполнения функций: ");
    while((scanf("%ld", &n)) == 1) {
        r = rev(n, 0);  
        printf("Рекурсивный результат: %ld\n", r);
        r = inter(n);
        printf("Интеративный результат: %ld\n\n", r);
        printf("Введите еще число для выполнения функций: ");

    }
    

    return 0;
}
//Y
