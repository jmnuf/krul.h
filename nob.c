#define NOB_IMPLEMENTATION
#include "nob.h"

#define BUILD_FOLDER "./build/"

Cmd cmd = {0};

void usage(const char *program_name) {
  printf("Usage: %s [FLAGS] [run [..RUN_ARGS]]\n", program_name);
  printf("    run        ---        Run built executable\n");
  printf("Flags:\n");
  printf("    -B         ---        Force re-building\n");
  printf("    -g         ---        Include debug information\n");
}

void cc_debug_info(Cmd *cmd) {
#if defined(_MSC_VER) && !defined(__clang__)
  cmd_append(cmd, "/DEBUG");
#else
  cmd_append(cmd, "-ggdb");
#endif
}

void cc_optimize(Cmd *cmd) {
#if defined(_MSC_VER) && !defined(__clang__)
  cmd_append(cmd, "/O2");
#else
  cmd_append(cmd, "-O3");
#endif
}

void cc_cstd(Cmd *cmd) {
#if defined(_MSC_VER) && !defined(__clang__)
  cmd_append(cmd, "/c11");
#else
  cmd_append(cmd, "-std=c99");
#endif
}

int main(int argc, char **argv) {
  NOB_GO_REBUILD_URSELF(argc, argv);
  const char *program_name = shift(argv, argc);

  bool should_run = false;
  bool force_rebuild = false;
  bool with_debug_info = false;
  while (argc > 0) {
    const char *arg = shift(argv, argc);

    if (strcmp(arg, "-B") == 0) {
      force_rebuild = true;
      continue;
    }

    if (strcmp(arg, "-g") == 0) {
      with_debug_info = true;
      continue;
    }

    if (strcmp(arg, "--help") == 0 || strcmp(arg, "help") == 0 || strcmp(arg, "-h") == 0) {
      usage(program_name);
      return 0;
    }

    if (strcmp(arg, "run") == 0) {
      should_run = true;
      break;
    }

    nob_log(WARNING, "Unknown argument, ignoring it: '%s'", arg);
  }

  if (!mkdir_if_not_exists(BUILD_FOLDER)) return 1;

  if (force_rebuild || needs_rebuild1(BUILD_FOLDER"krul.o", "krul.h")) {
    cmd_append(&cmd, "cc");
    cmd_append(&cmd, "-std=c99");
    cmd_append(&cmd, "-Wall", "-Wextra");
    cmd_append(&cmd, "-o", BUILD_FOLDER"krul.o");
    cmd_append(&cmd, "-DKRUL_IMPLEMENTATION");
    cmd_append(&cmd, "-c", "krul.h");
    cmd_append(&cmd, "-O3");
    if (!cmd_run(&cmd)) return 1;
  }

  const char *output_path = BUILD_FOLDER"krul";
  const char *input_paths[] = {
    "main.c",
    "krul.h",
  };
  const size_t input_paths_count = ARRAY_LEN(input_paths);
  if (force_rebuild || needs_rebuild(output_path, input_paths, input_paths_count)) {
    nob_cc(&cmd);
    nob_cc_flags(&cmd);
    nob_cc_output(&cmd, output_path);
    cc_cstd(&cmd);

    for (size_t i = 0; i < input_paths_count; ++i) {
      if (sv_ends_with_cstr(sv_from_cstr(input_paths[i]), ".h")) continue;
      nob_cc_inputs(&cmd, input_paths[i]);
    }

    if (with_debug_info) cc_debug_info(&cmd);
    else cc_optimize(&cmd);

    if (!cmd_run(&cmd)) return 1;
  }
  nob_log(INFO, "Unit %s is up to date", output_path);

  if (should_run) {
    cmd_append(&cmd, output_path);
    for (size_t i = 0; i < argc; ++i) {
      cmd_append(&cmd, argv[i]);
    }

    cmd_run(&cmd); // Build system doesn't care about executable failure. Nob will log run failure anyways
  }

  return 0;
}

