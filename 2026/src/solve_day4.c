#include <nob.h>

bool hasRepeatingPrefix(char *str, size_t strLen, size_t prefixLen) {
  if (prefixLen > strLen) return false;
  if (prefixLen == strLen) return true;
  for (size_t i = prefixLen; i < strLen; i += prefixLen) {
    for (size_t j = 0; j < prefixLen && j + i < strLen; j++) {
      if (str[j] == str[j + i]) {
        continue;
      } else if (str[j] == '?') {
        str[j] = str[j + i];
      } else if (str[j + i] == '?') {
        str[j + i] = str[j];
      } else {
        return false;
      }
    }
  }
  return true;
}

size_t minTotalInstructions(const char *input, size_t inputLen) {
  String_View sv = sv_from_parts(input, inputLen);
  size_t total = 0;
  while (sv.count > 0) {
    sv = sv_trim_left(sv);
    String_View line = sv_trim(sv_chop_by_delim(&sv, '\n'));
    {
      size_t savedTemp = temp_save();
      size_t prefixLen = 1;
      for(; prefixLen <= line.count; prefixLen++) {
        temp_rewind(savedTemp);
        char *tempCopy = (char *) temp_sv_to_cstr(line);
        if (hasRepeatingPrefix(tempCopy, line.count, prefixLen)) {
          break;
        }
      }
      temp_rewind(savedTemp);
      // nob_log(INFO, "Line: `"SV_Fmt"`, prefixLen: %zu", SV_Arg(line), prefixLen);
      total += prefixLen;
    }
  }
  return total;
}

bool isNotNewLine(void *ctx, void *item, size_t itemPosn, size_t sizeOfElement) {
  UNUSED(ctx);
  UNUSED(itemPosn);
  assert(sizeOfElement == sizeof(char));
  char x = *(char *) item;
  return x != '\n';
}

bool solve(const char *input, size_t inputLen) {
  size_t part1Ans = minTotalInstructions(input, inputLen);
  size_t newInputLen = inplace_partition((void *) input, inputLen*sizeof(*input), sizeof(*input), &isNotNewLine, NULL);
  size_t part2Ans = minTotalInstructions(input, newInputLen);
  fprintf(stdout, "Part 1: %zu\n", part1Ans);
  fprintf(stdout, "Part 2: %zu\n", part2Ans);
  return true;
}
