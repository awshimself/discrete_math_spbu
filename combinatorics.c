#include "combinatorics.h"
#include <stdlib.h>

static bool valid(int type, int n, int k) {
    if (type < 1 || type > 4) return false;
    if (n < 1 || k < 0) return false;
    if (type == 1 && k != n) return false;
    if (type != 4 && k > n) return false;
    return true;
}

static bool falling_product(int n, int k, uint64_t *out) {
    uint64_t value = 1;
    for (int i = 0; i < k; ++i) {
        int factor = n - i;
        if (value > UINT64_MAX / factor) return false;
        value *= factor;
    }
    *out = value;
    return true;
}

static uint64_t gcd(uint64_t a, uint64_t b) {
    while (b) {
        uint64_t r = a % b;
        a = b;
        b = r;
    }
    return a;
}

static bool choose(int n, int k, uint64_t *out) {
    if (k > n - k) k = n - k;
    uint64_t value = 1;
    for (int i = 1; i <= k; ++i) {
        uint64_t a = (uint64_t)(n - k + i);
        uint64_t d = gcd(a, (uint64_t)i);
        a /= d;
        value /= (uint64_t)i / d;
        if (value > UINT64_MAX / a) return false;
        value *= a;
    }
    *out = value;
    return true;
}

bool count(int type, int n, int k, uint64_t *out) {
    if (!out || !valid(type, n, k)) return false;
    if (type == 2) return choose(n, k, out);
    if (type == 4) return power(n, k, out);
    return falling_product(n, k, out);
}

bool factorial(int n, uint64_t *out) {
    return count(1, n, n, out);
}

bool binomial(int n, int k, uint64_t *out) {
    return count(2, n, k, out);
}

bool arrangements(int n, int k, uint64_t *out) {
    return count(3, n, k, out);
}

bool power(int n, int k, uint64_t *out) {
    if (n < 1 || k < 0 || !out) return false;
    uint64_t value = 1;
    if (n > 1) {
        for (int i = 0; i < k; ++i) {
            if (value > UINT64_MAX / n) return false;
            value *= n;
        }
    }
    *out = value;
    return true;
}

static bool count_after(int type, int n, int k, int i, int x, uint64_t *ways) {
    int left = k - i - 1;
    if (type == 2) return choose(n - x - 1, left, ways);
    return falling_product(n - i - 1, left, ways);
}

static bool already_used(const int *obj, int i, int x) {
    for (int j = 0; j < i; ++j) {
        if (obj[j] == x) return true;
    }
    return false;
}

static bool valid_object(int type, int n, int k, const int *obj, bool *used) {
    for (int i = 0; i < k; ++i) {
        int x = obj[i];
        if (x < 0 || x >= n) return false;
        if (type == 2 && i > 0 && obj[i - 1] >= x) return false;
        if (type == 3 || type == 1) {
            if (used) {
                if (used[x]) return false;
                used[x] = true;
            } else if (already_used(obj, i, x)) {
                return false;
            }
        }
    }
    return true;
}

bool rank(int type, int n, int k, const int *obj, uint64_t *idx) {
    if (!valid(type, n, k) || (k > 0 && !obj) || !idx) return false;
    if (!valid_object(type, n, k, obj, NULL)) return false;

    uint64_t number = 0;
    for (int i = 0; i < k; ++i) {
        if (type == 4) {
            if (number > (UINT64_MAX - obj[i]) / n) return false;
            number = number * n + obj[i];
            continue;
        }

        int start = 0;
        if (type == 2 && i > 0) start = obj[i - 1] + 1;
        for (int x = start; x < obj[i]; ++x) {
            if (type != 2 && already_used(obj, i, x)) continue;
            uint64_t ways;
            if (!count_after(type, n, k, i, x, &ways)) return false;
            if (number > UINT64_MAX - ways) return false;
            number += ways;
        }
    }
    *idx = number;
    return true;
}

int unrank(int type, int n, int k, uint64_t idx, int *obj) {
    if (!valid(type, n, k) || (k > 0 && !obj)) return -1;

    uint64_t total;
    if (count(type, n, k, &total) && idx >= total) return -2;

    if (type == 4) {
        for (int i = k - 1; i >= 0; --i) {
            obj[i] = (int)(idx % n);
            idx /= n;
        }
        return 0;
    }

    for (int i = 0; i < k; ++i) {
        int start = 0;
        int last = n - 1;
        if (type == 2) {
            if (i > 0) start = obj[i - 1] + 1;
            last = n - k + i;
        }
        for (int x = start; x <= last; ++x) {
            if (type != 2 && already_used(obj, i, x)) continue;
            uint64_t ways;
            if (!count_after(type, n, k, i, x, &ways) || idx < ways) {
                obj[i] = x;
                break;
            }
            idx -= ways;
        }
    }
    return 0;
}

bool next_obj(int type, int n, int k, int *obj) {
    if (!valid(type, n, k) || k == 0 || !obj) return false;

    bool *used = NULL;
    if (type == 1 || type == 3) {
        used = calloc(n, sizeof(bool));
        if (!used) return false;
    }
    if (!valid_object(type, n, k, obj, used)) {
        free(used);
        return false;
    }

    if (!used) {
        for (int i = k - 1; i >= 0; --i) {
            int limit = type == 2 ? n - k + i : n - 1;
            if (obj[i] == limit) continue;
            ++obj[i];
            for (int j = i + 1; j < k; ++j)
                obj[j] = type == 2 ? obj[j - 1] + 1 : 0;
            return true;
        }
        return false;
    }
    int largest = n - 1;
    while (largest >= 0 && used[largest]) --largest;
    for (int i = k - 1; i >= 0; --i) {
        int x = obj[i];
        used[x] = false;
        if (x > largest) {
            largest = x;
            continue;
        }
        ++x;
        while (used[x]) ++x;
        obj[i] = x;
        used[x] = true;
        int y = 0;
        for (int j = i + 1; j < k; ++j) {
            while (used[y]) ++y;
            obj[j] = y++;
        }
        free(used);
        return true;
    }
    free(used);
    return false;
}
