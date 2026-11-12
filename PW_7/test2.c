#include <stdio.h>
#include <ctype.h>
// var = 6
int main(void) {
    int c, i;

    while ((c = getchar()) != EOF) {
        if (c == '.' || c == '!' || c == '?') {
            i++;
        }
        
    }
    printf("Найдено предложений: %d\n", i);

    return 0;
}
//Y