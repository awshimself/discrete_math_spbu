#include "combinatorics.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void check_all(int type, int n, int k) {
    int a[6], b[6];
    uint64_t total, idx;
    assert(count(type, n, k, &total));
    assert(unrank(type, n, k, 0, a) == 0);
    for (uint64_t i = 0; i < total; ++i) {
        assert(rank(type, n, k, a, &idx) && idx == i);
        assert(unrank(type, n, k, i, b) == 0);
        assert(memcmp(a, b, (size_t)k * sizeof(int)) == 0);
        assert(next_obj(type, n, k, a) == (i + 1 < total));
        if (i + 1 < total) {
            int j = 0;
            while (j < k && a[j] == b[j]) ++j;
            assert(j < k && a[j] > b[j]);
        }
    }
    assert(memcmp(a, b, (size_t)k * sizeof(int)) == 0);
    assert(unrank(type, n, k, total, a) == -2);
}

int main(void) {
    uint64_t v;
    assert(factorial(5, &v) && v == 120);
    assert(binomial(5, 2, &v) && v == 10);
    assert(arrangements(5, 2, &v) && v == 20);
    assert(power(5, 2, &v) && v == 25);
    assert(factorial(20, &v) && v == UINT64_C(2432902008176640000));
    assert(!factorial(21, &v));
    assert(binomial(67, 33, &v) && v == UINT64_C(14226520737620288370));
    assert(!binomial(68, 34, &v));
    assert(!arrangements(21, 20, &v));
    assert(!power(2, 64, &v));

    for (int n = 1; n <= 6; ++n) {
        check_all(1, n, n);
        for (int k = 0; k <= n; ++k) {
            check_all(2, n, k);
            check_all(3, n, k);
        }
        for (int k = 0; k <= 6; ++k) check_all(4, n, k);
    }

    int a[65] = {1, 1};
    assert(unrank(1, 0, 0, 0, a) == -1);
    assert(unrank(2, 3, 4, 0, a) == -1);
    assert(unrank(3, 3, -1, 0, a) == -1);
    assert(unrank(4, 2, 1, 0, NULL) == -1);
    assert(!rank(3, 3, 2, a, &v));
    assert(!next_obj(1, 2, 2, a));
    a[1] = 0;
    assert(!rank(2, 3, 2, a, &v));
    assert(!rank(4, 1, 2, a, &v));
    assert(unrank(2, 3, 0, 0, NULL) == 0);
    assert(unrank(4, 2, 64, UINT64_MAX, a) == 0);
    assert(rank(4, 2, 64, a, &v) && v == UINT64_MAX);
    assert(!rank(4, 2, 65, a, &v));
    puts("OK");
    return 0;
}
