#include "cat.h"

int parsser(Flags* flags, char* files[], int argc, char* argv[]);

int main(int argc, char* argv[]) {
  Flags flags;
  char* files[argc];
  int fileCount = parsser(&flags, files, argc, argv);
  read_file_with_flags(files, fileCount, flags);
  return 0;
}

int parsser(Flags* flags, char* files[], int argc, char* argv[]) {
  int fileCount = 0;
  flags->b = 0;
  flags->n = 0;
  flags->s = 0;
  flags->v = 0;
  flags->e = 0;
  flags->t = 0;
  for (int i = 1; i < argc; i++) {
    if (!strcmp(argv[i], "-b") || !strcmp(argv[i], "--number-nonblank")) {
      flags->b = 1;
      flags->n = 0;
    } else if (!strcmp(argv[i], "-e")) {
      flags->e = 1;
      flags->v = 1;
    } else if (!strcmp(argv[i], "-n") || !strcmp(argv[i], "--number")) {
      if (flags->b != 1) flags->n = 1;
    } else if (!strcmp(argv[i], "-s") || !strcmp(argv[i], "--squeeze-blank")) {
      flags->s = 1;
    } else if (!strcmp(argv[i], "-t")) {
      flags->t = 1;
      flags->v = 1;
    } else if (!strcmp(argv[i], "-v")) {
      flags->v = 1;
    } else if (!strcmp(argv[i], "-E")) {
      flags->e = 1;
    } else if (!strcmp(argv[i], "-T")) {
      flags->t = 1;
    } else {
      files[fileCount] = argv[i];
      fileCount++;
    }
  }
  return fileCount;
}