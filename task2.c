// task2.c — gcc task2.c -o task2 -lm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// e через ряд: e = sum 1/n!
double e_series(double e) {
    double s = 1, t = 1;
    for (int n = 1; t > e; n++) {
        t /= n;
        s += t;
    }
    return s;
}

// e через предел: e = lim (1 + 1/n)^n
double e_limit(double e) {
    double p = 0, c = 2;
    for (int n = 1; fabs(c - p) > e; ) {
        p = c;
        n++;
        c = pow(1 + 1.0 / n, n);
    }
    return c;
}

// e как решение уравнения ln x = 1
double e_eq(double e) {
    double x = 2;
    while (fabs(log(x) - 1) > e)
        x -= (log(x) - 1) * x;
    return x;
}

// pi через ряд: pi = 4 * sum (-1)^(n-1)/(2n-1)
double pi_series(double e) {
    double s = 0, t;
    int n = 1;
    do {
        t = 4.0 * ((n % 2) ? 1 : -1) / (2 * n - 1);
        s += t;
        n++;
    } while (fabs(t) > e);
    return s;
}

// pi через предел (формула с факториалами)
double pi_limit(double e) {
    double p = 0, c = 0;
    for (int n = 2; fabs(c - p) > e; ) {
        p = c;
        n++;
        c = pow(pow(2.0, n) * tgamma(n + 1), 4) / (n * pow(tgamma(2 * n + 1), 2));
    }
    return c;
}

// pi как решение уравнения cos x = -1
double pi_eq(double e) {
    double x = 3;
    while (fabs(cos(x) + 1) > e)
        x -= (cos(x) + 1) / (-sin(x));
    return x;
}

// ln 2 через ряд: ln 2 = sum (-1)^(n-1)/n
double ln2_series(double e) {
    double s = 0, t;
    for (int n = 1; (t = ((n % 2) ? 1.0 : -1.0) / n), fabs(t) > e; n++)
        s += t;
    return s;
}

// ln 2 через предел: ln 2 = lim n(2^(1/n) - 1)
double ln2_limit(double e) {
    double p = 0, c = 0;
    for (int n = 2; fabs(c - p) > e; ) {
        p = c;
        n++;
        c = n * (pow(2, 1.0 / n) - 1);
    }
    return c;
}

// ln 2 как решение уравнения e^x = 2
double ln2_eq(double e) {
    double x = 0.5;
    while (fabs(exp(x) - 2) > e)
        x -= (exp(x) - 2) / exp(x);
    return x;
}

// sqrt(2) через бесконечное произведение
double sqrt2_series(double e) {
    double p = 1, t;
    for (int k = 2; fabs((t = pow(2, pow(2, -k))) - 1) > e && k < 2000; k++)
        p *= t;
    return p;
}

// sqrt(2) через рекуррентный предел
double sqrt2_limit(double e) {
    double x = -0.5, n;
    do {
        n = x - x * x / 2 + 1;
        if (fabs(n - x) < e) break;
        x = n;
    } while (1);
    return n;
}

// sqrt(2) как решение уравнения x^2 = 2
double sqrt2_eq(double e) {
    double x = 1.5;
    while (fabs(x * x - 2) > e)
        x -= (x * x - 2) / (2 * x);
    return x;
}

// gamma через ряд
double gamma_series(double e) {
    double s = -M_PI * M_PI / 6, t;
    int k = 2;
    do {
        double q = floor(sqrt((double)k));
        t = 1 / (q * q) - 1.0 / k;
        s += t;
        k++;
    } while (fabs(t) > e && k < 2000000);
    return s;
}

// gamma через предел: H_m - ln m
double gamma_limit(double e) {
    double p = 0, c = 0;
    int m = 10;
    do {
        p = c;
        m *= 2;
        double H = 0;
        for (int i = 1; i <= m; i++)
            H += 1.0 / i;
        c = H - log((double)m);
    } while (fabs(c - p) > e);
    return c;
}

// gamma через экстраполяцию (уравнение)
double gamma_eq(double e) {
    double g1 = 0, g2 = 0;
    int n = 10000;
    for (int step = 0; step < 30; step++) {
        double H = 0;
        for (int i = 1; i <= n; i++)
            H += 1.0 / i;
        g2 = H - log((double)n);
        if (fabs(g2 - g1) < e) break;
        g1 = g2;
        n *= 2;
    }
    return 2 * g2 - g1;
}

// Вывести все три способа для выбранной константы
void print_const(const char *name, double eps) {
    if (!strcmp(name, "e")) {
        printf("ряд: %.12f  предел: %.12f  ур: %.12f\n", e_series(eps), e_limit(eps), e_eq(eps));
    } else if (!strcmp(name, "pi")) {
        printf("ряд: %.12f  предел: %.12f  ур: %.12f\n", pi_series(eps), pi_limit(eps), pi_eq(eps));
    } else if (!strcmp(name, "ln2")) {
        printf("ряд: %.12f  предел: %.12f  ур: %.12f\n", ln2_series(eps), ln2_limit(eps), ln2_eq(eps));
    } else if (!strcmp(name, "sqrt2")) {
        printf("ряд: %.12f  предел: %.12f  ур: %.12f\n", sqrt2_series(eps), sqrt2_limit(eps), sqrt2_eq(eps));
    } else if (!strcmp(name, "gamma")) {
        printf("ряд: %.12f  предел: %.12f  ур: %.12f\n", gamma_series(eps), gamma_limit(eps), gamma_eq(eps));
    } else {
        printf("Неизвестная константа\n");
    }
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Нужно: %s <e|pi|ln2|sqrt2|gamma> <eps>\n", argv[0]);
        return 1;
    }
    char *end;
    double eps = strtod(argv[2], &end);
    if (*end || end == argv[2] || eps <= 0 || eps >= 1) {
        printf("eps в (0;1)\n");
        return 1;
    }
    print_const(argv[1], eps);
    return 0;
}
