#include <stdio.h>

#define NOB_IMPLEMENTATION
#include "thirdparty/nob.h"

#define BUILD_DIR "build"
#define NUM_DAYS  5
#define RUN_TESTS true

bool compile_day(Cmd *cmd, Procs *procs, size_t day) {
  bool result = false;
  size_t tempSaved = temp_save();
  const char *solverCode = temp_sprintf("src/solve_day%zu.c", day);
  if (!file_exists(solverCode)) {
    nob_log(INFO, "Skipping: File: `%s` does not exists!", solverCode);
    return_defer(true);
  }
  const char *buildDir = temp_sprintf("%s/day%zu", BUILD_DIR, day);
  if (!mkdir_if_not_exists(buildDir)) {
    return_defer(false);
  }
  const char *outFile = temp_sprintf("%s/day%zu", buildDir, day);
  nob_log(INFO, "Compiling Exe: `%s`", outFile);
  // const char *sourceFiles[3] = {"src/main.c", "src/utils.h", solverCode};
  // if (!needs_rebuild(outFile, sourceFiles, ARRAY_LEN(sourceFiles))) {
  //   nob_log(INFO, "Skipping: Exe: `%s` does not require recompilation", outFile);
  //   return_defer(false);
  // }
  const char *daySpecificSolveHeaderFile = temp_sprintf("%s/solve.h", buildDir);
  if (!copy_file(solverCode, daySpecificSolveHeaderFile)) {
    return_defer(false);
  }
  cmd_append(cmd, "cc");
  cmd_append(cmd, "-Wall", "-Wextra", "-Werror");
  cmd_append(cmd, "-Wno-comment");
  cmd_append(cmd, "-O2");
  cmd_append(cmd, "-o", outFile);
  cmd_append(cmd, "-I", "thirdparty/");
  cmd_append(cmd, "-I", "src/");
  cmd_append(cmd, "-I", buildDir);
  cmd_append(cmd, "src/main.c");
  if (!cmd_run(cmd, .async=procs)) {
    return_defer(false);
  }

  result = true;
defer:
  temp_rewind(tempSaved);
  return result;
}

bool run_test(String_Builder *sb, Cmd *cmd, size_t testNo, size_t day, const char *inputFile, const char *expectedOutputFile) {
  bool result = false;
  size_t tempSaved = temp_save();
  size_t sbSaved = sb->count;
  nob_log(INFO, "Testing Day: %zu with Input File: `%s`, Expected Output File: `%s`", day, inputFile, expectedOutputFile);
  const char *buildDir = temp_sprintf("%s/day%zu", BUILD_DIR, day);
  const char *exeFile = temp_sprintf("%s/day%zu", buildDir, day);
  const char *testRunOutput = temp_sprintf("%s/testOutput%zu", buildDir, testNo);

  cmd_append(cmd, exeFile, inputFile);
  if (!cmd_run(cmd, .stdout_path=testRunOutput)) {
    return_defer(false);
  }

  size_t testRunOutputStart = sb->count;
  if (!read_entire_file(testRunOutput, sb)) {
    return_defer(false);
  }
  size_t testRunOutputEnd = sb->count;

  size_t expectedOutputStart = sb->count;
  if (!read_entire_file(expectedOutputFile, sb)) {
    return_defer(false);
  }
  size_t expectedOutputEnd = sb->count;

  String_View testRunOutputSV = sv_from_parts(sb->items + testRunOutputStart, testRunOutputEnd - testRunOutputStart);
  String_View expectedOutputSV = sv_from_parts(sb->items + expectedOutputStart, expectedOutputEnd - expectedOutputStart);

  if (!sv_eq(testRunOutputSV, expectedOutputSV)) {
    nob_log(ERROR, "Test %zu failed!", testNo);
    nob_log(INFO, "Test Run Output:");
    fprintf(stdout, SV_Fmt, SV_Arg(testRunOutputSV));
    nob_log(INFO, "Expected Output:");
    fprintf(stdout, SV_Fmt, SV_Arg(expectedOutputSV));
    result = false;
  } else {
    nob_log(INFO, "Test %zu succeeded!", testNo);
    result = true;
  }

defer:
  temp_rewind(tempSaved);
  sb->count = sbSaved;
  return result;
}

int main(int argc, char **argv) {
  GO_REBUILD_URSELF(argc, argv);
  int result = 1;
  Cmd cmd = {0};
  Procs procs = {0};
  String_Builder sb = {0};
  if (!mkdir_if_not_exists(BUILD_DIR)) {
    return_defer(1);
  }

  // Compile all days
  {
    for (size_t day = 1; day <= NUM_DAYS; day++) {
      if (!compile_day(&cmd, &procs, day)) {
        return_defer(1);
      }
    }
    if (!procs_flush(&procs)) {
      return_defer(1);
    }
  }

  // Test Cases
  if (RUN_TESTS) {
    size_t totalTestCases = 0;
    size_t totalFailed = 0;
#define TEST(day, inputFile, expectedOutputFile)                                             \
    do {                                                                                     \
      totalTestCases++;                                                                      \
      if (!run_test(&sb, &cmd, __COUNTER__ + 1, (day), (inputFile), (expectedOutputFile))) { \
        totalFailed++;                                                                       \
      }                                                                                      \
    } while(0)

    TEST(1, "./test_files/day1/sample_input1", "./test_files/day1/sample_output1");
    TEST(1, "./test_files/day1/input"        , "./test_files/day1/output");

    TEST(2, "./test_files/day2/sample_input1", "./test_files/day2/sample_output1");
    TEST(2, "./test_files/day2/sample_input2", "./test_files/day2/sample_output2");
    TEST(2, "./test_files/day2/sample_input3", "./test_files/day2/sample_output3");
    TEST(2, "./test_files/day2/sample_input4", "./test_files/day2/sample_output4");
    TEST(2, "./test_files/day2/sample_input5", "./test_files/day2/sample_output5");
    TEST(2, "./test_files/day2/input"        , "./test_files/day2/output");

    TEST(3, "./test_files/day3/sample_input1" , "./test_files/day3/sample_output1");
    TEST(3, "./test_files/day3/sample_input2" , "./test_files/day3/sample_output2");
    TEST(3, "./test_files/day3/sample_input3" , "./test_files/day3/sample_output3");
    TEST(3, "./test_files/day3/sample_input4" , "./test_files/day3/sample_output4");
    TEST(3, "./test_files/day3/sample_input5" , "./test_files/day3/sample_output5");
    TEST(3, "./test_files/day3/sample_input6" , "./test_files/day3/sample_output6");
    TEST(3, "./test_files/day3/sample_input7" , "./test_files/day3/sample_output7");
    TEST(3, "./test_files/day3/sample_input8" , "./test_files/day3/sample_output8");
    TEST(3, "./test_files/day3/sample_input9" , "./test_files/day3/sample_output9");
    TEST(3, "./test_files/day3/sample_input10", "./test_files/day3/sample_output10");
    TEST(3, "./test_files/day3/input"         , "./test_files/day3/output");

    TEST(4, "./test_files/day4/sample_input1", "./test_files/day4/sample_output1");
    TEST(4, "./test_files/day4/sample_input2", "./test_files/day4/sample_output2");
    TEST(4, "./test_files/day4/input"        , "./test_files/day4/output");

    TEST(5, "./test_files/day5/sample_input1", "./test_files/day5/sample_output1");
    TEST(5, "./test_files/day5/input"        , "./test_files/day5/output");

    assert(totalTestCases >= totalFailed);
    size_t totalSucceeded = totalTestCases - totalFailed;
    nob_log(INFO, "Total Test Cases: %zu, %zu succeeded, %zu failed", totalTestCases, totalSucceeded, totalFailed);
  }

  result = 0;
defer:
  free(cmd.items);
  free(procs.items);
  free(sb.items);
  return result;
}
