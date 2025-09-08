#include "grep.h"

void print_grep(Grep_options* options, char* filename, regex_t* re) {
  char* line = NULL;
  int line_length = 0;

  int line_count = 0;
  int find_line_count = 0;
  FILE* file = fopen(filename, "r");
  size_t size_len = 0;

  if (file != NULL) {
    while ((line_length = getline(&line, &size_len, file)) != -1) {
      line_count++;
      check_all_patterns(options, re, filename, line, line_length,
                         &find_line_count, &line_count);
    }
    check_flags(options, filename, find_line_count, line_count);
    if (line) free(line);
    fclose(file);
  } else {
    if (!options->s) {
      printf("s21_grep: %s: No such file or directory\n", filename);
    }
  }
}
void check_flags(Grep_options* options, char* filename, int find_line_count,
                 int line_count) {
  int is_terminal = isatty(fileno(stdout));
  if (options->v) {
    find_line_count = line_count - find_line_count;
  }
  if (!options->l && options->c) {
    print_filename(options, filename);

    printf("%d\n", find_line_count);
  }
  if (options->l && find_line_count > 0) {
    if (is_terminal) {
      printf(PURPLE);
    }
    printf("%s\n", filename);
    if (is_terminal) {
      printf(RESET);
    }
  }
}
void check_all_patterns(Grep_options* options, regex_t* re, char* filename,
                        char* line, int line_length, int* find_line_count,
                        int* line_count) {
  int error = 0;
  int res = 0;
  line_length = line_length + 1 - 1;
  error = regcom_with_flag_i(options, re);
  if (!error) {
    res = !regexec(re, line, 0, NULL, 0);
    if (res) {
      (*find_line_count)++;
    }
    print_with_options(options, re, filename, line, *line_count, line_length,
                       res);

    regfree(re);
  }
}
void print_with_options(Grep_options* options, regex_t* re, char* filename,
                        char* line, int line_count, int line_length, int res) {
  if ((res && !options->v) || (!res && options->v)) {
    if (!options->c && !options->l) {
      if (options->o) {
        process_match(line, re, filename, line_count, options);
      } else {
        print_filename(options, filename);
        print_line_count(options, line_count);

        beautiful_red_print(line, re);

        if (line[line_length - 1] != '\n') {
          printf("\n");
        }
      }
    }
  }
}
int regcom_with_flag_i(Grep_options* options, regex_t* re) {
  int error = 0;
  if (options->i) {
    error = regcomp(re, options->patterns, REG_EXTENDED | REG_ICASE);
  } else {
    error = regcomp(re, options->patterns, REG_EXTENDED);
  }
  return error;
}
void beautiful_red_print(char* line, regex_t* re) {
  regmatch_t match;
  size_t step = 0;

  if (line[strlen(line) - 1] == '\n') {
    line[strlen(line) - 1] = '\0';
  }
  while (step < strlen(line)) {
    int res = regexec(re, line + step, 1, &match, 0);
    if (res != 0) {
      break;
    }
    if (match.rm_eo != 0) {
      for (size_t i = step; i < match.rm_so + step; i++) {
        printf("%c", (line[i]));
      }
      print_match(line, match, step);
      step += match.rm_eo;
    } else {
      step++;
    }
  }
  for (size_t i = step; i < strlen(line); i++) {
    printf("%c", (line[i]));
  }
}
void print_match(char* line, regmatch_t match, int step) {
  int is_terminal = isatty(fileno(stdout));
  for (int i = match.rm_so; i < match.rm_eo; i++) {
    if (is_terminal) {
      printf(RED);
    }
    printf("%c", (line[step + i]));
    if (is_terminal) {
      printf(RESET);
    }
  }
}
void print_line_count(Grep_options* options, int line_count) {
  int is_terminal = isatty(fileno(stdout));
  if (options->n) {
    if (is_terminal) {
      printf(GREEN);
    }
    printf("%d", line_count);
    if (is_terminal) {
      printf(BLUE);
    }
    printf(":");
    if (is_terminal) {
      printf(RESET);
    }
  }
}
void print_filename(Grep_options* options, char* filename) {
  int is_terminal = isatty(fileno(stdout));
  if (!options->h) {
    if (is_terminal) {
      printf(PURPLE);
    }
    printf("%s", filename);
    if (is_terminal) {
      printf(BLUE);
    }
    printf(":");
    if (is_terminal) {
      printf(RESET);
    }
  }
}
void process_match(char* line, regex_t* re, char* filename, int line_count,
                   Grep_options* options) {
  regmatch_t match;
  size_t step = 0;

  while (step < strlen(line)) {
    int res = regexec(re, line + step, 1, &match, 0);
    if (res != 0) {
      break;
    }
    if (match.rm_eo != 0) {
      print_filename(options, filename);
      print_line_count(options, line_count);
      print_match(line, match, step);
      printf("\n");
      step += match.rm_eo;
    } else {
      step++;
    }
  }
}
void set_default(Grep_options* options) {
  options->i = 0;
  options->v = 0;
  options->c = 0;
  options->l = 0;
  options->n = 0;
  options->h = 0;
  options->s = 0;
  options->o = 0;
  options->patterns = NULL;
  options->patterns_size = 0;
}
int parse_options(int argc, char* argv[], Grep_options* options) {
  int opt, error = 0;
  set_default(options);

  while ((opt = getopt(argc, argv, "e:ivclnhsf:o")) != -1 && !error) {
    switch (opt) {
      case 'e':
        error = add_patterns(optarg, options);
        break;
      case 'i':
        options->i = 1;
        break;
      case 'v':
        options->v = 1;
        break;
      case 'c':
        options->c = 1;
        break;
      case 'l':
        options->l = 1;
        break;
      case 'n':
        options->n = 1;
        break;
      case 'h':
        options->h = 1;
        break;
      case 's':
        options->s = 1;
        break;
      case 'f':
        error = add_patterns_from_file(optarg, options);
        break;
      case 'o':
        options->o = 1;
        break;
      default:
        break;
    }
  }

  if (!error) {
    if (options->patterns_size == 0 && argv[optind] != NULL) {
      add_patterns(argv[optind], options);
      optind++;
    }
  }

  if (optind >= argc) {
    error = 1;
    print_error(options, "Usage: s21_grep [OPTION]... PATTERNS [FILE]...");
  }

  if (argc - optind == 1) {
    options->h = 1;
  }

  return error;
}
int add_patterns(char* line, Grep_options* options) {
  int error = 0;
  int size = 0;

  if (line) {
    size = strlen(line);

    if (options->patterns_size == 0) {
      options->patterns = malloc((size + 3) * sizeof(char));

      if (options->patterns != NULL) {
        options->patterns_size = size + 3;
        options->patterns[0] = '\0';
        add_part_of_patterns(options, line);
      } else {
        error = 1;
        print_error(options, "Memory allocation error");
      }
    } else {
      options->patterns =
          realloc(options->patterns, options->patterns_size + size + 3);
      if (options->patterns != NULL) {
        options->patterns_size += size + 3;
        strcat(options->patterns, "|");
        add_part_of_patterns(options, line);
      } else {
        error = 1;
        print_error(options, "Memory allocation error");
      }
    }
  }

  return error;
}
void add_part_of_patterns(Grep_options* options, char* optarg) {
  strcat(options->patterns, "(");
  strcat(options->patterns, optarg);
  strcat(options->patterns, ")");
}
void print_error(Grep_options* options, char* message) {
  if (!options->s) {
    printf("%s\n", message);
  }
}
int add_patterns_from_file(char* filename, Grep_options* options) {
  int error = 0, line_lenght = 0;
  char* line = NULL;
  size_t n = 0;
  FILE* file = fopen(filename, "r");

  if (file != NULL) {
    while ((line_lenght = getline(&line, &n, file)) != -1) {
      if (line[line_lenght - 1] == '\n') {
        line[line_lenght - 1] = '\0';
      }
      if (line) {
        add_patterns(line, options);
      }
    }
    if (line) free(line);
    fclose(file);

  } else {
    error = 1;
    if (!options->s)
      printf("s21_grep: %s: No such file or directory\n", filename);
  }

  return error;
}