#include "combinatorics.h"
#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
static uint64_t read_number(uint64_t max) {
    char text[32];
    char *end;
    if (scanf("%31s", text) == 1 && text[0] != '-') {
        errno = 0;
        uint64_t number = strtoull(text, &end, 10);
        if (errno == 0 && *end == '\0' && number <= max && end - text < 31) {
            return number;
        }
    }
    puts("Ошибка ввода");
    exit(1);
}

int main(void) {
    puts("1. Объект по номеру");
    puts("2. Номер по объекту");
    int mode = (int)read_number(2);

    puts("1. Перестановка");
    puts("2. Сочетание");
    puts("3. Размещение без повторений");
    puts("4. Размещение с повторениями");
    int type = (int)read_number(4);
    if (mode == 0 || type == 0) return 1;

    puts("Введите n");
    int n = (int)read_number(INT_MAX);
    int k = n;
    if (type != 1) {
        puts("Введите k");
        k = (int)read_number(INT_MAX);
    }

    if (n == 0 || (k > n && type != 4)) {
        puts("Неверные n или k");
        return 1;
    }

    int *obj = calloc(k, sizeof(int));
    if (k > 0 && obj == NULL) {
        puts("Недостаточно памяти");
        return 1;
    }

    int result = 0;
    if (mode == 1) {
        puts("Введите номер с нуля");
        uint64_t number = read_number(UINT64_MAX);
        if (unrank(type, n, k, number, obj) == 0) {
            for (int i = 0; i < k; ++i) printf("%d ", obj[i]);
            putchar('\n');
        } else {
            puts("Номер вне диапазона");
            result = 1;
        }
    } else {
        puts("Введите элементы через пробел");
        for (int i = 0; i < k; ++i) obj[i] = (int)read_number(INT_MAX);
        uint64_t number;
        if (rank(type, n, k, obj, &number)) {
            printf("%" PRIu64 "\n", number);
        } else {
            puts("Неверный объект или слишком большой номер");
            result = 1;
        }
    }

    free(obj);
    return result;
}
