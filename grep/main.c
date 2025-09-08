#include "grep.h"

int main(int argc, char* argv[]) {
  Grep_options options;
  regex_t re;
  int error = parse_options(argc, argv, &options);
  // printf("%s size - %d\n", options.patterns, options.patterns_size);
  if (!error) {
    for (int i = optind; i < argc; i++) {
      if (!error) {
        print_grep(&options, argv[i], &re);
      }
    }
  }

  free(options.patterns);

  return error;
}