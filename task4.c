// task4.c — gcc task4.c -o task4
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Проверить, латинская ли буква
int is_lat(int c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

// Флаг -d: исключить арабские цифры
void flag_d(FILE *fin, FILE *fout) {
    int c;
    while ((c = fgetc(fin)) != EOF)
        if (c < '0' || c > '9') fputc(c, fout);
}

// Флаг -i: для каждой строки — количество латинских букв
void flag_i(FILE *fin, FILE *fout) {
    char line[4096];
    while (fgets(line, sizeof line, fin)) {
        int n = 0;
        for (char *p = line; *p; p++)
            if (is_lat((unsigned char)*p)) n++;
        fprintf(fout, "%d\n", n);
    }
}

// Флаг -s: для каждой строки — количество символов, отличных от латинских букв, цифр и пробела
void flag_s(FILE *fin, FILE *fout) {
    char line[4096];
    while (fgets(line, sizeof line, fin)) {
        int n = 0;
        for (char *p = line; *p; p++) {
            unsigned char u = *p;
            if (u == '\n' || u == '\r') continue;
            if (!is_lat(u) && !(u >= '0' && u <= '9') && u != ' ') n++;
        }
        fprintf(fout, "%d\n", n);
    }
}

// Флаг -a: заменить нецифровые символы на их ASCII-код в 16-ричной системе
void flag_a(FILE *fin, FILE *fout) {
    int c;
    while ((c = fgetc(fin)) != EOF)
        if (c >= '0' && c <= '9') fputc(c, fout);
        else fprintf(fout, "%X", (unsigned char)c);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Нужно: %s <-d|-i|-s|-a>[-n] <вход> [выход]\n", argv[0]);
        return 1;
    }
    if (argv[1][0] != '-' && argv[1][0] != '/') {
        printf("Флаг с '-' или '/'\n");
        return 1;
    }
    char f;
    int has_n = 0;
    if (argv[1][1] == 'n') {
        has_n = 1;
        f = argv[1][2];
    } else f = argv[1][1];
    if (f != 'd' && f != 'i' && f != 's' && f != 'a') {
        printf("Действие: %c\n", f);
        return 1;
    }
    const char *in = argv[2];
    const char *out = has_n ? argv[3] : NULL;
    if (has_n && argc < 4) {
        printf("Нужен выход\n");
        return 1;
    }
    FILE *fin = fopen(in, "r");
    if (!fin) {
        printf("Не открыть '%s'\n", in);
        return 1;
    }
    char *outname = malloc(strlen(in) + 5);
    if (has_n) sprintf(outname, "%s", out);
    else sprintf(outname, "out_%s", in);
    FILE *fout = fopen(outname, "w");
    if (!fout) {
        printf("Не открыть '%s'\n", outname);
        fclose(fin);
        free(outname);
        return 1;
    }
    if (f == 'd') flag_d(fin, fout);
    else if (f == 'i') flag_i(fin, fout);
    else if (f == 's') flag_s(fin, fout);
    else if (f == 'a') flag_a(fin, fout);
    fclose(fin);
    fclose(fout);
    free(outname);
    printf("Готово: %s\n", has_n ? out : "out_<вход>");
    return 0;
}
