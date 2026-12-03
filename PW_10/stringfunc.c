#include "stringfunc.h"

// Проверка на букву для KOI8-R
static int letter(unsigned char c) {
    if (c >= 'A' && c <= 'Z')
        return 1;
    if (c >= 'a' && c <= 'z')
        return 1;
    if (c >= 0xC0)
        return 1;
    if (c == 0xB3 || c == 0xA3)   // ё и Ё 
        return 1;
    return 0;
}

// Проверка на цифру 0-9
static int digit(unsigned char c){
    return c >= '0' && c <= '9';
}

int task_char(void) {
    unsigned long freq[256];
    int c, i;

    for (i = 0; i < 256; i++) {
        freq[i] = 0;
    }

    while ((c = getchar()) != EOF) {
        freq[(unsigned int)c]++;  
    }

    for (i = 0; i < 256; i++) { // символ не встречался строку не печатаем
        if (freq[i] == 0) 
            continue;

        if (i == '\n')  // спецсимволы печатаются текстом
            printf("\\n");
        else if (i == '\t')
            printf("\\t");
        else if (i == '\r')
            printf("\\r");
        else 
            printf("%c", i); // остальные как есть

        printf("\t%lu\n", freq[i]);
    }
    return 0;
}

// Маршрут 2/6: сумма всех цифр в тексте
int task_digit_sum(void) {
    int c;
    long sum = 0;

    while ((c = getchar()) != EOF) {
        unsigned char ch = (unsigned char)c;

        if (ch >= '0' && ch <= '9')
            sum += ch - '0';
    }
    printf("%ld\n", sum);
    return 0;
}

// Маршрут 3/1: сколько базовых слов начинается с последней буквы первого слова
int task_words(void) {
    int c; 
    int word = 0; // флаг - сейчас идёт базовое слово 
    unsigned char first_ch = 0; // первый символ текущего слова 
    unsigned char last_ch = 0; // последняя буква текущего слова 
    unsigned char target = 0; // буква из первого слова
    int first_done = 0; // первое слово уже обработано или нет
    long count = 0;  // счётчик

    while ((c = getchar()) != EOF) {
        unsigned char ch = (unsigned char)c;

        if (letter(ch) || digit(ch)) {
            if (!word) {
                word = 1;
                first_ch = ch;
                last_ch = 0;               
            }
            if (letter(ch)) 
                last_ch = ch;
        } else if (word) {
            // слово закончилось разделителем
            if (!first_done) {
                if (last_ch == 0) {
                    // первое слово не содержит букв
                    printf("0\n");
                    return 0;
                }
                target = last_ch;
                first_done = 1;
            }
            if (first_ch == target)
                count++;
            word = 0;
        }
    }

    // последнее слово могло закончиться концом потока, а не разделителем
    if (word) {
        if (!first_done) {
            if (last_ch == 0) {
                // первое слово не содержит букв
                printf("0\n");
                return 0;
            }
            target = last_ch;
            first_done = 1;
        }
        if (first_ch == target) 
            count++;
    }

    if (!first_done)
        printf("0\n"); // слов в тексте нет
    else 
        printf("%ld\n", count);

    return 0;
}
/*
                Таблица транслитерации в порядке байтов KOI8-R
    а -> a
    б -> b
    в -> v
    г -> g
    д -> d
    е -> e
    ё -> yo
    ж -> zh
    з -> z
    и -> i
    й -> y
    к -> k
    л -> l
    м -> m
    н -> n
    о -> o
    п -> p
    р -> r
    с -> s
    т -> t
    у -> u
    ф -> f
    х -> kh
    18 / 19
    ц -> ts
    ч -> ch
    ш -> sh
    щ -> shch
    ъ -> пустая строка
    ы -> y
    ь -> пустая строка
    э -> e
    ю -> yu
    я -> ya
*/



static const char *translit_letter[32] = { // ё = 0xA1 и Ё = 0xB1 лежат вне диапазона и обрабатываются отдельно
                    "yu", "a",  "b",  "ts", "d",  "e",  "f",  "g", // 0xC0..0xCF
                    "kh", "i",  "y",  "k",  "l",  "m",  "n",  "o",
                    "p",  "ya", "r",  "s",  "t",  "u",  "zh", "v", // 0xD0..0xDF
                    "",   "y",  "z",  "sh", "e",  "shch", "ch", ""};


// Маршрут 4/10: транслитерация русского текста
int translit(void) {
    int c;

    while ((c = getchar()) != EOF) {
        unsigned char ch = (unsigned char)c;

        if (ch == 0xA1) {
            printf("yo"); //ё
            continue;
        }
        if (ch == 0xB1) {                     
            printf("Yo"); // Ё
            continue;
        }
        if (ch >= 0xC0 && ch <= 0xDF) { // строчные
            printf("%s", translit_letter[ch - 0xC0]);
            continue;
        }
        if (ch >= 0xE0) {       // заглавные
            const char *s = translit_letter[ch - 0xE0];

            if (s[0] >= 'a' && s[0] <= 'z') // первую строчную букву транслита делаем заглавной
                printf("%c%s", s[0] - 'a' + 'A', s + 1);
            else
                printf("%s", s);    // Ъ, Ь - пустая строка
            continue;
        }
        printf("%c", ch); // выводим )
    }
    return 0;
}