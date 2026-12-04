#ifndef UTILS_H_
#define UTILS_H_

#include <ctype.h>

#include <nob.h>

bool sv_as_int(String_View sv, int *out);
bool sv_contains(String_View sv, char x);

void memswap(void *x, void *y, size_t size);

size_t inplace_partition(
    void *arr, size_t arrLen, size_t sizeOfElement,
    bool (*filter)(void *ctx, void *item, size_t itemPosn, size_t sizeOfElement),
    void *ctx);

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

#endif // UTILS_IMPLEMENTATION_GAURD_
#endif // UTILS_IMPLEMENTATION
