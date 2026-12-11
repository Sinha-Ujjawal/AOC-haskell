#include <stdio.h>

#include <nob.h>
#include <nob_ht.h>
#include <nob_hash.h>
#include <nob_deque.h>
#include <nob_ext.h>
#include <nob_graph.h>

#include <utils.h>

bool solve(char *input, size_t inputLen);
#include <solve.h>

int main(int argc, char **argv) {
  int result = 1;
  String_Builder sb = {0};
  if (argc == 0) {
    nob_log(ERROR, "From where are you running this!");
    return_defer(1);
  }
  const char *program = shift_args(&argc, &argv);
#define USAGE                                   \
  do {                                          \
    nob_log(ERROR, "%s <input-file>", program); \
  } while (0)

  if (argc == 0) {
    USAGE;
    nob_log(ERROR, " No input file provided!");
    return_defer(1);
  }
  const char *file = shift_args(&argc, &argv);

  if (!read_entire_file(file, &sb)) {
    return_defer(1);
  }

  if (!solve(sb.items, sb.count)) {
    return_defer(1);
  }

  result = 0;
defer:
  free(sb.items);
  return result;
}

#define NOB_IMPLEMENTATION
#include <nob.h>

#define NOB_HASH_IMPLEMENTATION
#include <nob_hash.h>

#define NOB_GRAPH_IMPLEMENTATION
#include <nob_graph.h>

#define UTILS_IMPLEMENTATION
#include <utils.h>
