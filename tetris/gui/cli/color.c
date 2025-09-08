#include "tetris_frontend.h"

void init_tetris_colors() {
  start_color();
  use_default_colors();

  init_color(COLOR_ORANGE, 1000, 500, 0);
  init_color(COLOR_PINK, 1000, 750, 900);

  init_pair(COLOR_MY_RED, COLOR_MY_RED, -1);
  init_pair(COLOR_ORANGE, COLOR_ORANGE, -1);
  init_pair(COLOR_YELLOW, COLOR_YELLOW, -1);
  init_pair(COLOR_MAGENTA, COLOR_MAGENTA, -1);
  init_pair(COLOR_GREEN, COLOR_GREEN, -1);
  init_pair(COLOR_BLUE, COLOR_BLUE, -1);
  init_pair(COLOR_PINK, COLOR_PINK, -1);
}