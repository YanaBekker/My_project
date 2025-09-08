#ifndef TETRIS_BACKEND_H
#define TETRIS_BACKEND_H

#include <ncurses.h>
#include <stdlib.h>
#include <string.h>

#include "defines.h"
#include "objects.h"

void gameInfo_init(GameInfo_t* game, int* shift_interval);
void generate_next_figure(GameInfo_t* game, Tetromino* new_figure);
void rotate_matrix(Tetromino* tet);
bool can_rotate(GameInfo_t* game, tetramino_pos* tet);
void place_figure(GameInfo_t* game, tetramino_pos tet);
void clear_figure(GameInfo_t* game, tetramino_pos tet);
void clear_field(GameInfo_t* game);
bool check_attaching(GameInfo_t* game, tetramino_pos tet);
bool check_collide_left(GameInfo_t* game, tetramino_pos tet);
bool check_collide_right(GameInfo_t* game, tetramino_pos tet);
void assemble_line(GameInfo_t* game);
void update_state(GameInfo_t* game, int* shift_interval);

int load_high_score(const char filename[]);
void save_high_score_if_needed(GameInfo_t* game, const char filename[]);
void free_field(GameInfo_t* game);

#endif