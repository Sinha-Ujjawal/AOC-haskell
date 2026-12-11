#ifndef UTILS_H_
#define UTILS_H_

#include <ctype.h>

#include <nob.h>

typedef struct {
  size_t n;
  size_t k;
  bool isRepeated;
  // DA representing a stack of indices in [0..n) of length k
  size_t *items;
  size_t count;
  size_t capacity;
} Combinator;

bool sv_as_int(String_View sv, int *out);
bool sv_contains(String_View sv, char x);
String_View sv_chop_by_sv(String_View *sv, String_View delim);

void memswap(void *x, void *y, size_t size);

size_t inplace_partition(
    void *arr, size_t arrLen, size_t sizeOfElement,
    bool (*filter)(void *ctx, void *item, size_t itemPosn, size_t sizeOfElement),
    void *ctx);

void reset_combinator(Combinator *combinator, size_t n, size_t k, bool isRepeated);
bool next_combination(Combinator *combinator);

#endif  // UTILS_H_

#ifdef UTILS_IMPLEMENTATION
#ifndef UTILS_IMPLEMENTATION_GAURD_
#define UTILS_IMPLEMENTATION_GAURD_

bool sv_as_int(String_View sv, int *out) {
  int sign = 1;
  *out = 0;
  if (sv.count <= 0) return false;
  if (*sv.data == '-') {
    sv.data++;
    sv.count--;
    sign = -1;
  }
  if (sv.count <= 0) return false;
  while (sv.count > 0) {
    if (!isdigit(*sv.data)) return false;
    *out = 10 * (*out) + (*sv.data - '0');
    sv.data++;
    sv.count--;
  }
  *out = (*out) * sign;
  return true;
}

bool sv_contains(String_View sv, char x) {
  while (sv.count > 0) {
    if (x == *sv.data) return true;
    sv.data++;
    sv.count--;
  }
  return false;
}

String_View sv_chop_by_sv(String_View *sv, String_View delim) {
  String_View ret = {.data = sv->data, .count = 0};
  while (sv->count > 0 && !sv_starts_with(*sv, delim)) {
    ret.count++;
    sv->data++;
    sv->count--;
  }
  sv_chop_prefix(sv, delim);
  return ret;
}

void memswap(void *x, void *y, size_t size) {
  char *xAsBytes = x;
  char *yAsBytes = y;
  for (size_t i = 0; i < size; i++) {
    char temp = xAsBytes[i];
    xAsBytes[i] = yAsBytes[i];
    yAsBytes[i] = temp;
  }
}

size_t inplace_partition(
    void *arr, size_t arrLen, size_t sizeOfElement,
    bool (*filter)(void *ctx, void *item, size_t itemPosn, size_t sizeOfElement),
    void *ctx) {
  // 0000100000111
  // ^
  // ^ ^
  // ^  ^
  // ^   ^
  // 1000000000111
  //  ^  ^
  assert(arrLen % sizeOfElement == 0);
  size_t firstZero = 0;
  while (firstZero < arrLen && filter(ctx, arr + firstZero, firstZero / sizeOfElement, sizeOfElement)) {
    firstZero += sizeOfElement;
  }
  if (firstZero >= arrLen) return arrLen / sizeOfElement;
  size_t cursor = firstZero + sizeOfElement;
  while (cursor < arrLen) {
    if (filter(ctx, arr + cursor, cursor / sizeOfElement, sizeOfElement)) {
      memswap(arr + firstZero, arr + cursor, sizeOfElement);
      firstZero += sizeOfElement;
    }
    cursor += sizeOfElement;
  }
  return firstZero / sizeOfElement;
}

void reset_combinator(Combinator *combinator, size_t n, size_t k, bool isRepeated) {
  combinator->n = n;
  combinator->k = k;
  combinator->isRepeated = isRepeated;
  combinator->count = 0;
  for (size_t i = 0; i < k; i++) {
    da_append(combinator, isRepeated ? 0 : i);
  }
}

bool next_combination(Combinator *combinator) {
  if (combinator->k == 0) {
    return false;
  }
  size_t m = combinator->n - 1;
  while (combinator->count > 0 && da_last(combinator) >= m) {
    UNUSED(da_pop(combinator));
    if (!combinator->isRepeated) {
      m--;
    }
  }
  if (combinator->count == 0) {
    return false;
  }
  da_last(combinator)++;
  while (combinator->count < combinator->k) {
    size_t last = da_last(combinator);
    da_append(combinator, combinator->isRepeated ? 0 : (last+1));
  }
  return true;
}

#endif // UTILS_IMPLEMENTATION_GAURD_
#endif // UTILS_IMPLEMENTATION
