#include <stdio.h>
#include <ctype.h>
// var = 18
int main(void) {
    int c;

    while ((c = getchar()) != EOF) {
        if (isspace((unsigned char)c)) {
            putchar(' ');
        } else {
            putchar(c);
        }
    
        
    }
    //printf("\n");

    return 0;
}
//NS