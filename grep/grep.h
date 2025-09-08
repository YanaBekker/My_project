#ifndef GREP
#define GREP

#define RED "\x1B[1m\x1B[31m"
#define GREEN "\x1B[32m"
#define PURPLE "\x1B[35m"
#define BLUE "\x1B[34m"
#define RESET "\x1B[0m"

#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

typedef struct {
  char* patterns;
  int patterns_size;
  int real_size;
  int i;
  int v;
  int c;
  int l;
  int n;
  int h;
  int s;
  int o;
} Grep_options;

void print_grep(Grep_options* options, char* filename, regex_t* re);
int parse_options(int argc, char* argv[], Grep_options* options);
void print_filename(Grep_options* options, char* filename);
void print_line_count(Grep_options* options, int line_count);
void print_with_options(Grep_options* options, regex_t* re, char* filename,
                        char* line, int line_count, int line_length, int res);
void print_error(Grep_options* options, char* message);
void add_part_of_patterns(Grep_options* options, char* line);
void beautiful_red_print(char* line, regex_t* re);
int regcom_with_flag_i(Grep_options* options, regex_t* re);
void print_match(char* line, regmatch_t match, int step);
int add_patterns(char* line, Grep_options* options);
int add_patterns_from_file(char* optarg, Grep_options* options);
void set_default(Grep_options* options);
void process_match(char* line, regex_t* re, char* filename, int line_count,
                   Grep_options* options);
void check_all_patterns(Grep_options* options, regex_t* re, char* filename,
                        char* line, int line_length, int* find_line_count,
                        int* line_count);
void check_flags(Grep_options* options, char* filename, int find_line_count,
                 int line_count);

#endif
