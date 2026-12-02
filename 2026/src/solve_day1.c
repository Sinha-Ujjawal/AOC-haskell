#include <nob.h>
#include <nob_hash.h>
#include <nob_ht.h>
#include <nob_heapq.h>

#include <utils.h>

bool solve(const char *input, size_t inputLen) {
  if (inputLen == 0) return true;

  typedef struct {
      embed_ht_kv_slot(int, size_t);
  } ContainerIdCountSlot;

  bool result = false;
  struct {
    ContainerIdCountSlot *items;
    size_t count;
    size_t capacity;
  } heap = {0};
  {
    String_View sv = sv_from_parts(input, inputLen);
    struct {
        embed_ht_with_slot(ContainerIdCountSlot);
    } ht = {0};
#define is_int_eql(x, y) ((x) == (y))
    while (sv.count > 0) {
      sv = sv_trim_left(sv);
      String_View line = sv_trim(sv_chop_by_delim(&sv, '\n'));
      int containerId = 0;
      if (!sv_as_int(line, &containerId)) {
        nob_log(ERROR, "Could not parse line: `"SV_Fmt"` as integer!", SV_Arg(line));
        return_defer(false);
      }
      size_t keyIdx = 0;
      ht_insert_key(&ht, hash_int, is_int_eql, containerId, &keyIdx);
      ht.items[keyIdx].value += 1;
    }
    heap.items = ht.items;
    heap.count = ht.capacity;
    heap.capacity = ht.capacity;
#undef is_int_eql
  }
  assert(heap.items != NULL);

#define solve_part(part, cmp_fn)                   \
  do {                                             \
    heap.count = heap.capacity;                    \
    heapify(heap, 2, cmp_fn);                      \
    for (size_t i = 0; i < 3 && heap.count > 0;) { \
      ContainerIdCountSlot slot = {0};             \
      heappop(&heap, 2, cmp_fn, &slot);            \
      if (!slot.is_occupied) continue;             \
      part *= slot.key;                            \
      i++;                                         \
    }                                              \
  } while (0)

  size_t part1 = 1;
  size_t part2 = 1;
#define part1_cmp_fn(x, y) ((x).value >= (y).value)
  solve_part(part1, part1_cmp_fn);
#undef part1_cmp_fn
#define part2_cmp_fn(x, y) ((x).value <= (y).value)
  solve_part(part2, part2_cmp_fn);
#undef part2_cmp_fn

  fprintf(stdout, "Part 1: %zu\n", part1);
  fprintf(stdout, "Part 2: %zu\n", part2);

  result = true;
defer:
  free(heap.items);
  return result;
}
