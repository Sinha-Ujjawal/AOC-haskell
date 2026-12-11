#include <utils.h>

typedef enum {
  OpKindIntegerAppend,
  OpKindIntegerMultiply,
  OpKindIntegerDivide,
  OpKindReplaceInteger,
  OpKindConvertOctal,
} OpKind;

typedef struct {
  OpKind kind;
  uint64_t param1;
  uint64_t param2;
} Op;

typedef struct {
  Op *items;
  size_t count;
  size_t capacity;
} Ops;

void print_op(Op op) {
  switch (op.kind) {
    case OpKindIntegerAppend: {
      fprintf(stdout, "[%zu]\n", op.param1);
    } break;
    case OpKindIntegerMultiply: {
      fprintf(stdout, "[*%zu]\n", op.param1);
    } break;
    case OpKindIntegerDivide: {
      fprintf(stdout, "[/%zu]\n", op.param1);
    } break;
    case OpKindReplaceInteger: {
      fprintf(stdout, "[%zu->%zu]\n", op.param1, op.param2);
    } break;
    case OpKindConvertOctal: {
      fprintf(stdout, "[oct]\n");
    } break;
  }
}

uint64_t reverse_append(uint64_t to, uint64_t frm) {
  do {
    to *= 10;
    to += frm % 10;
    frm /= 10;
  } while (frm > 0);
  return to;
}

uint64_t concat_uints(uint64_t x, uint64_t y) {
  uint64_t yReversed = reverse_append(0, y);
  do {
    x *= 10;
    x += yReversed % 10;
    yReversed /= 10;
    y /= 10;
  } while (y > 0);
  return x;
}

bool uint_ends_with(uint64_t *x, uint64_t suffix) {
  if ((*x) < suffix) {
    return false;
  }
  if (suffix == 0) {
    if ((*x) % 10 == 0) {
      *x = (*x) / 10;
      return true;
    }
    return false;
  }
  uint64_t temp = *x;
  uint64_t acc1 = 0;
  uint64_t acc2 = 0;
  while (suffix > 0 && acc1 == acc2) {
    acc1 = (acc1 * 10) + temp%10;
    acc2 = (acc2 * 10) + suffix%10;
    temp /= 10;
    suffix /= 10;
  }
  if (acc1 == acc2) {
    *x = temp;
    return true;
  }
  return false;
}

uint64_t to_octal_uint64(uint64_t val) {
    uint64_t result = 0;
    uint64_t place = 1;

    while (val > 0) {
        result += (val & 7ULL) * place;
        val >>= 3;
        place *= 10ULL;
    }

    return result;
}

size_t num_digits(uint64_t x) {
  size_t ret = 0;
  do {
    x /= 10;
    ret++;
  } while (x > 0);
  return ret;
}

uint64_t apply_op(uint64_t x, Op op) {
  switch (op.kind) {
    case OpKindIntegerAppend: {
      return concat_uints(x, op.param1);
    } break;
    case OpKindIntegerMultiply: {
      return x * op.param1;
    } break;
    case OpKindIntegerDivide: {
      return x / op.param1;
    } break;
    case OpKindReplaceInteger: {
      uint64_t acc = 1;
      do {
        if (uint_ends_with(&x, op.param1)) {
          acc = reverse_append(acc, op.param2);
        } else {
          acc = reverse_append(acc, x%10);
          x /= 10;
        }
      } while (x > 0);
      uint64_t ret = 0;
      do {
        ret *= 10;
        ret += acc % 10;
        acc /= 10;
      } while (acc > 1);
      return ret;
    } break;
    case OpKindConvertOctal: {
      return to_octal_uint64(x);
    } break;
  }
  return 0;
}

bool parse_op_from_token(String_View token, Op *op) {
  memset(op, 0, sizeof(Op));
  String_View sv = token;
  if (!sv_starts_with(sv, sv_from_cstr("["))) {
    nob_log(ERROR, "Parsing Error: Expected token to start with `[`, got token: `"SV_Fmt"`", SV_Arg(token));
    return false;
  }
  if (!sv_ends_with(sv, sv_from_cstr("]"))) {
    nob_log(ERROR, "Parsing Error: Expected token to end with `]`, got token: `"SV_Fmt"`", SV_Arg(token));
    return false;
  }
  // Unwrap [...] to ...
  sv.count -= 2;
  sv.data++;

  if (sv.count == 0) {
    nob_log(ERROR, "Parsing Error: Nothing to unwrap in token: `"SV_Fmt"`", SV_Arg(token));
    return false;
  }

  // nob_log(INFO, "Token: `"SV_Fmt"`", SV_Arg(token));

#define parse_int_from_sv(sv, x)                                                                            \
  do {                                                                                                      \
    if (!sv_as_int(sv, &x)) {                                                                               \
      nob_log(ERROR, "Parsing Error: Could not parse integer in token: `"SV_Fmt"`", SV_Arg(token));         \
      return false;                                                                                         \
    }                                                                                                       \
    if (x < 0) {                                                                                            \
      nob_log(ERROR, "Parsing Error: Parsed integer must be positive in token: `"SV_Fmt"`", SV_Arg(token)); \
      return false;                                                                                         \
    }                                                                                                       \
  } while (0)

  if (*sv.data == '*') {
    sv.count--;
    sv.data++;
    int x;
    parse_int_from_sv(sv, x);
    op->kind = OpKindIntegerMultiply;
    op->param1 = (uint64_t) x;
  } else if (*sv.data == '/') {
    sv.count--;
    sv.data++;
    int x;
    parse_int_from_sv(sv, x);
    op->kind = OpKindIntegerDivide;
    op->param1 = (uint64_t) x;
  } else if (sv_eq(sv, sv_from_cstr("bksp"))) {
    op->kind = OpKindIntegerDivide;
    op->param1 = 10;
  } else if (sv_eq(sv, sv_from_cstr("oct"))) {
    op->kind = OpKindConvertOctal;
  } else {
    String_View left = sv_chop_by_sv(&sv, sv_from_cstr("->"));
    int x;
    parse_int_from_sv(left, x);
    op->param1 = (uint64_t) x;
    if (sv.count == 0) {
      op->kind = OpKindIntegerAppend;
    } else {
      parse_int_from_sv(sv, x);
      op->kind = OpKindReplaceInteger;
      op->param2 = (uint64_t) x;
    }
  }

#undef parse_int_from_sv
  return true;
}

typedef embed_ht_key_slot(uint64_t) Uint64_Set_Slot;
typedef embed_ht_with_slot(Uint64_Set_Slot) Uint64_Set;

typedef struct {
  Ops ops;
  Uint64_Set setForPart1;
  Uint64_Set setForPart2;
} Context;

void apply_buttons_to_current_microwave_value(void *ctx, Nob_Graph_Node node, Nob_Graph_Nodes *neighbors) {
  uint64_t currentVal = (uint64_t) node;
  Context *context = ctx;
  da_foreach(Op, it, &context->ops) {
    uint64_t newVal = apply_op(currentVal, *it);
    if (currentVal != newVal && num_digits(newVal) <= 4) {
      da_append(neighbors, ((void *) newVal));
    }
  }
}

size_t hash_microwave_value(Nob_Graph_Node node) {
  return hash_uint((uint64_t) node);
}

bool two_microwave_values_are_eql(Nob_Graph_Node node1, Nob_Graph_Node node2) {
  return ((uint64_t) node1) == ((uint64_t) node2);
}

bool collect_microwave_values(void *ctx, Nob_Graph_Rel rel_node) {
#define compare_fn(x, y) ((x) == (y))
  Context *context = ctx;
  uint64_t value = (uint64_t) rel_node.node;
  size_t htIndex;
  if (rel_node.depth <= 3) {
    ht_insert_key(
        &context->setForPart1,
        hash_uint, compare_fn,
        value, &htIndex);
  }
  ht_insert_key(
      &context->setForPart2,
      hash_uint, compare_fn,
      value, &htIndex);
  return true;
#undef compare_fn
}

bool solve(char *input, size_t inputLen) {
  bool result = false;
  Context ctx = {0};
  String_View sv = sv_from_parts(input, inputLen);
  String_View line = sv_trim(sv_chop_by_delim(&sv, '\n'));
  while (line.count > 0) {
    line = sv_trim(line);
    String_View token = sv_trim(sv_chop_by_delim(&line, ' '));
    Op op = {0};
    if (!parse_op_from_token(token, &op)) {
      return_defer(false);
    }
    da_append(&ctx.ops, op);
  }

  graph_bfs(
      &ctx, 0,
      apply_buttons_to_current_microwave_value,
      hash_microwave_value,
      two_microwave_values_are_eql,
      collect_microwave_values);

  size_t part1Ans = 0;
  size_t part2Ans = 0;
  ht_foreach(Uint64_Set_Slot, it, &ctx.setForPart1) {
    part1Ans += it->key;
  }
  ht_foreach(Uint64_Set_Slot, it, &ctx.setForPart2) {
    part2Ans += it->key;
  }
  fprintf(stdout, "Part 1: %zu\n", part1Ans);
  fprintf(stdout, "Part 2: %zu\n", part2Ans);

  result = true;
defer:
  free(ctx.ops.items);
  free(ctx.setForPart1.items);
  free(ctx.setForPart2.items);
  return result;
}
