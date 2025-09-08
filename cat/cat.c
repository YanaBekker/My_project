#include "cat.h"

void read_file_with_flags(char* files[], int fileCount, Flags flags) {
  struct stat path_stat;
  int fileNumber = 0;
  int line_count = 1;
  int new_line_count = 0;
  int prevCh = '\n';

  while (fileNumber < fileCount) {
    if (stat(files[fileNumber], &path_stat) == 0) {
      if (S_ISREG(path_stat.st_mode)) {
        FILE* file = fopen(files[fileNumber], "r");
        print_file(flags, file, &prevCh, &new_line_count, &line_count);
        fclose(file);
      } else if (S_ISDIR(path_stat.st_mode)) {
        printf("s21_cat: %s: Is a directory\n", files[fileNumber]);
      } else {
        printf("s21_cat: %s is another type of file\n", files[fileNumber]);
      }
    } else {
      printf("s21_cat: %s: No such file or directory\n", files[fileNumber]);
    }
    fileNumber++;
  }
}
void print_file(Flags flags, FILE* file, int* prevCh, int* new_line_count,
                int* line_count) {
  int ch;
  while ((ch = fgetc(file)) != EOF) {
    if (flags.s) {
      if (apply_s(*prevCh, ch, new_line_count)) {
        continue;
      }
    }
    if (flags.b) {
      print_b(*prevCh, ch, line_count);
    } else if (flags.n) {
      print_n(*prevCh, line_count);
    }
    if (flags.e) {
      print_e(ch);
    }
    if (flags.t) {
      print_t(&ch);
    }
    if (flags.v) {
      print_v(&ch);
    }
    printf("%c", ch);
    *prevCh = ch;
  }
}
int apply_s(int prevCh, int ch, int* new_line_count) {
  if (prevCh == '\n' && ch == '\n') {
    (*new_line_count)++;
    if ((*new_line_count) > 1) {
      return 1;
    }
  } else {
    (*new_line_count) = 0;
  }
  return 0;
}
void print_b(int prevCh, int ch, int* line_count) {
  if (prevCh == '\n' && ch != '\n') {
    printf("%6d\t", (*line_count)++);
  }
}
void print_n(int prevCh, int* line_count) {
  if (prevCh == '\n') {
    printf("%6d\t", (*line_count)++);
  }
}
void print_e(int ch) {
  if (ch == '\n') {
    printf("$");
  }
}
void print_t(int* ch) {
  if (*ch == '\t') {
    printf("^");
    *ch = 'I';
  }
}
void print_v(int* ch) {
  if ((*ch >= 0 && *ch < 9) || (*ch > 10 && *ch < 32)) {
    printf("^");
    *ch += 64;
  } else if (*ch == 127) {
    printf("^");
    *ch = 63;
  }
};