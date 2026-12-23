// task3.c — gcc task3.c -o task3 -lm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Сравнить два вещественных числа с точностью e
int feq(double a, double b, double e) {
    return fabs(a - b) < e;
}

// Флаг -q: решения квадратного уравнения при всех перестановках
void flag_q(double e, double c[3]) {
    int p[6][3] = {{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};
    for (int k = 0; k < 6; k++) {
        double a = c[p[k][0]], b = c[p[k][1]], cc = c[p[k][2]];
        printf("%.4g x^2 + %.4g x + %.4g = 0: ", a, b, cc);
        if (feq(a, 0, e)) {
            if (feq(b, 0, e)) {
                if (feq(cc, 0, e)) printf("любые x\n");
                else printf("нет решений\n");
            } else printf("x=%.6g\n", -cc / b);
        } else {
            double D = b * b - 4 * a * cc;
            if (feq(D, 0, e)) printf("x=%.6g\n", -b / (2 * a));
            else if (D < 0) printf("нет корней\n");
            else printf("x1=%.6g x2=%.6g\n", (-b + sqrt(D)) / (2 * a), (-b - sqrt(D)) / (2 * a));
        }
    }
}

// Флаг -m: кратно ли a числу b
void flag_m(long long a, long long b) {
    printf("%lld %s %lld\n", a, a % b == 0 ? "кратно" : "не кратно", b);
}

// Флаг -t: могут ли три числа быть сторонами прямоугольного треугольника
void flag_t(double e, double s[3]) {
    for (int i = 0; i < 2; i++)
        for (int j = i + 1; j < 3; j++)
            if (s[i] > s[j]) {
                double t = s[i];
                s[i] = s[j];
                s[j] = t;
            }
    printf(feq(s[0] * s[0] + s[1] * s[1], s[2] * s[2], e) ? "Да, прямоугольный\n" : "Нет\n");
}

// Прочитать count вещественных чисел из argv[3..]
int read_doubles(int argc, char **argv, double *out, int count) {
    for (int i = 0; i < count; i++) {
        char *end;
        out[i] = strtod(argv[3 + i], &end);
        if (*end || end == argv[3 + i]) {
            printf("'%s' не число\n", argv[3 + i]);
            return 0;
        }
    }
    return 1;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Нужно: %s <-q|-m|-t> ...\n", argv[0]);
        return 1;
    }
    if (argv[1][0] != '-' && argv[1][0] != '/') {
        printf("Флаг с '-' или '/'\n");
        return 1;
    }
    char f = argv[1][1];
    if (f == 'q') {
        if (argc != 6) {
            printf("Нужно: -q eps a b c\n");
            return 1;
        }
        double e = atof(argv[2]);
        if (e <= 0 || e >= 1) {
            printf("eps в (0;1)\n");
            return 1;
        }
        double c[3];
        if (!read_doubles(argc, argv, c, 3)) return 1;
        flag_q(e, c);
    } else if (f == 'm') {
        if (argc != 4) {
            printf("Нужно: -m a b\n");
            return 1;
        }
        char *e1, *e2;
        long long a = strtoll(argv[2], &e1, 10);
        long long b = strtoll(argv[3], &e2, 10);
        if (*e1 || *e2 || e1 == argv[2] || e2 == argv[3]) {
            printf("Нужны целые\n");
            return 1;
        }
        if (a == 0 || b == 0) {
            printf("Числа ненулевые\n");
            return 1;
        }
        flag_m(a, b);
    } else if (f == 't') {
        if (argc != 6) {
            printf("Нужно: -t eps a b c\n");
            return 1;
        }
        double e = atof(argv[2]);
        if (e <= 0 || e >= 1) {
            printf("eps в (0;1)\n");
            return 1;
        }
        double s[3];
        if (!read_doubles(argc, argv, s, 3)) return 1;
        for (int i = 0; i < 3; i++)
            if (s[i] <= 0) {
                printf("Стороны > 0\n");
                return 1;
            }
        flag_t(e, s);
    } else {
        printf("Неизвестный флаг: %s\n", argv[1]);
        return 1;
    }
    return 0;
}
