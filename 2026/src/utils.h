#ifndef UTILS_H_
#define UTILS_H_

#include <ctype.h>

#include <nob.h>

bool sv_as_int(String_View sv, int *out);
bool sv_contains(String_View sv, char x);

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

#endif // UTILS_IMPLEMENTATION_GAURD_
#endif // UTILS_IMPLEMENTATION
