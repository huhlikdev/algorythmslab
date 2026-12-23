// task1.c — gcc task1.c -o task1 -lm
#include <stdio.h>
#include <stdlib.h>

// Флаг -h: вывести натуральные числа до 100, кратные x
void flag_h(long long x) {
    if (x == 0) {
        printf("На 0 делить нельзя\n");
        return;
    }
    int found = 0;
    for (int i = 1; i <= 100; i++)
        if (i % x == 0) {
            printf("%d ", i);
            found = 1;
        }
    if (!found) printf("нет таких");
    printf("\n");
}

// Флаг -p: проверить, простое ли число x
void flag_p(long long x) {
    if (x < 2) {
        printf("%lld не простое и не составное\n", x);
        return;
    }
    int prime = 1;
    for (long long i = 2; i * i <= x; i++)
        if (x % i == 0) {
            prime = 0;
            break;
        }
    printf("%lld — %s\n", x, prime ? "простое" : "составное");
}

// Флаг -s: разбить число на 16-ричные цифры
void flag_s(long long x) {
    if (x < 0) {
        printf("-");
        x = -x;
    }
    char buf[64];
    int n = 0;
    do {
        int d = x % 16;
        buf[n++] = d < 10 ? '0' + d : 'A' + d - 10;
        x /= 16;
    } while (x);
    while (n--)
        printf("%c%c", buf[n], n ? ' ' : '\n');
}

// Флаг -e: таблица степеней оснований 1..10, показатели 1..x
void flag_e(long long x) {
    if (x < 1 || x > 10) {
        printf("x от 1 до 10\n");
        return;
    }
    for (int n = 1; n <= x; n++) {
        for (int k = 1; k <= 10; k++) {
            long long v = 1;
            for (int p = 0; p < n; p++)
                v *= k;
            printf("%10lld", v);
        }
        printf("\n");
    }
}

// Флаг -a: сумма натуральных чисел от 1 до x
void flag_a(long long x) {
    if (x < 0) {
        printf("x < 0\n");
        return;
    }
    printf("%lld\n", x * (x + 1) / 2);
}

// Флаг -f: факториал числа x
void flag_f(long long x) {
    if (x < 0) {
        printf("x < 0\n");
        return;
    }
    unsigned long long r = 1;
    for (long long i = 2; i <= x; i++)
        r *= i;
    printf("%llu\n", r);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Нужно: %s <число> <-h|-p|-s|-e|-a|-f>\n", argv[0]);
        return 1;
    }
    char *end;
    long long x = strtoll(argv[1], &end, 10);
    if (*end || end == argv[1]) {
        printf("'%s' не число\n", argv[1]);
        return 1;
    }
    if (argv[2][0] != '-' && argv[2][0] != '/') {
        printf("Флаг с '-' или '/'\n");
        return 1;
    }
    char f = argv[2][1];
    if (f == 'h') flag_h(x);
    else if (f == 'p') flag_p(x);
    else if (f == 's') flag_s(x);
    else if (f == 'e') flag_e(x);
    else if (f == 'a') flag_a(x);
    else if (f == 'f') flag_f(x);
    else {
        printf("Неизвестный флаг: %s\n", argv[2]);
        return 1;
    }
    return 0;
}
