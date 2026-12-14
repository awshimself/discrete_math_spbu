#include <stdbool.h>
#include <stdint.h>


bool factorial(int n, uint64_t *out);
bool binomial(int n, int k, uint64_t *out);
bool arrangements(int n, int k, uint64_t *out);
bool power(int n, int k, uint64_t *out);
bool count(int type, int n, int k, uint64_t *out);
bool rank(int type, int n, int k, const int *obj, uint64_t *idx);
int unrank(int type, int n, int k, uint64_t idx, int *obj);
bool next_obj(int type, int n, int k, int *obj);
