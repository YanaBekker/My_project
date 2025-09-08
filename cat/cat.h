#ifndef CAT
#define CAT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

typedef struct {
  int b;
  int n;
  int s;
  int v;
  int e;
  int t;
} Flags;

void read_file_with_flags(char* files[], int fileCount, Flags flags);
void print_file(Flags flags, FILE* file, int* prevCh, int* new_line_count,
                int* line_count);
int apply_s(int prevCh, int ch, int* new_line_count);
void print_b(int prevCh, int ch, int* line_count);
void print_n(int prevCh, int* line_count);
void print_e(int ch);
void print_t(int* ch);
void print_v(int* ch);

#endif
