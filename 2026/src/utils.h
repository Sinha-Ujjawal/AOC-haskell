#ifndef UTILS_H_
#define UTILS_H_

#include <ctype.h>

#include <nob.h>

bool sv_as_int(String_View sv, int *out);

#endif  // UTILS_H_

#ifdef UTILS_IMPLEMENTATION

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

#endif // UTILS_IMPLEMENTATION
