#include <nob.h>

#include <utils.h>

bool isHashOrDot(void *ctx, void *item, size_t itemPosn, size_t sizeOfElement) {
  int *width = ctx;
  assert(sizeOfElement == sizeof(char));
  char x = *((char *) item);
  bool isHashOrDot = (x == '#') || (x == '.');
  if (!isHashOrDot && *width < 0) {
    *width = itemPosn;
  }
  return isHashOrDot;
}

bool solve(const char *input, size_t inputLen) {
  if (inputLen == 0) {
    nob_log(INFO, "No input!");
    return true;
  }
  struct {
    const char *grid;
    size_t width;
    size_t height;
  } grid = {};
  {
    int width = -1;
    size_t cnt = inplace_partition((void *) input, inputLen, sizeof(*input), &isHashOrDot, &width);
    if (cnt == 0) {
      nob_log(INFO, "No grid to solve!");
      return true;
    }
    // nob_log(INFO, "cnt: %zu, width: %d", cnt, width);
    if (cnt % width != 0) {
      nob_log(ERROR, "Invalid shape of the grid!");
      return false;
    }
    int height = cnt / width;

    grid.grid   = input;
    grid.width  = width;
    grid.height = height;
  }
#define gridAt(y, x) grid.grid[(y)*grid.width + (x)]
  size_t numOfSquares = 0;
  for (size_t y = 0; y < grid.height; y++) {
    for (size_t x = 0; x < grid.width; x++) {
      if (gridAt(y, x) == '#') {
        size_t remainingWidth = grid.width - x;
        size_t remainingHeight = grid.height - y;
        size_t kMax = remainingWidth < remainingHeight ? remainingWidth : remainingHeight;
        for (size_t k = 1; k < kMax; k++) {
          if (gridAt(y, x + k) == '#' && gridAt(y + k, x) == '#' && gridAt(y + k, x + k) == '#') {
            numOfSquares++;
          }
        }
      }
    }
  }
#undef gridAt
  fprintf(stdout, "Part 1: %zu\n", numOfSquares);
  return true;
}
