#include <nob.h>

typedef struct {
  size_t totalDistance;
  size_t curr;
} Tracker;

Tracker next_track_point(Tracker currTracker, char instr) {
  String_View tape = sv_from_cstr("roygbv");
  if (!sv_contains(tape, instr)) return currTracker;
  Tracker nextTracker = currTracker;
  do {
    nextTracker.curr = (nextTracker.curr + 1) % tape.count;
    nextTracker.totalDistance++;
  } while (tape.data[nextTracker.curr] != instr);
  return nextTracker;
}

void solve_part1(String_View line) {
  Tracker currTracker = {0};
  while (line.count > 0) {
    String_View instr = sv_chop_left(&line, 1);
    currTracker = next_track_point(currTracker, *instr.data);
  }
  fprintf(stdout, "Part 1: %zu\n", currTracker.totalDistance);
}

void solve_part2(String_View line) {
  Tracker currTracker = {0};
  while (line.count > 0) {
    Tracker nextBestTracker = currTracker;
    size_t nextBestInstrPosn = 0;
    for (size_t nextInstrPosn = 0; nextInstrPosn < line.count; nextInstrPosn++) {
      Tracker nextTracker = next_track_point(currTracker, line.data[nextInstrPosn]);
      if (nextTracker.totalDistance > nextBestTracker.totalDistance) {
        nextBestTracker = nextTracker;
        nextBestInstrPosn = nextInstrPosn;
      }
    }
    {
      char *dataMutable = (char *) line.data;
      swap(char, dataMutable[nextBestInstrPosn], dataMutable[0]);
    }
    currTracker = nextBestTracker;
    line.data++;
    line.count--;
  }
  fprintf(stdout, "Part 2: %zu\n", currTracker.totalDistance);
}

bool solve(const char *input, size_t inputLen) {
  String_View sv = sv_from_parts(input, inputLen);
  String_View line = sv_trim(sv_chop_by_delim(&sv, '\n'));
  solve_part1(line);
  solve_part2(line);
  return true;
}
