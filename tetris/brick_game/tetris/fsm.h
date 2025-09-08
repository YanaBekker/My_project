#ifndef FSM_H
#define FSM_H

#include <time.h>

#include "../../gui/cli/tetris_frontend.h"
#include "defines.h"
#include "objects.h"
#include "tetris_backend.h"

void set_action(int user_input);
void set_state(tetris_state state);

tetris_state return_state();
UserAction_t return_action();

void userInput(UserAction_t action, int hold);
GameInfo_t updateCurrentState();

void on_start_state();
void on_spawn_state();
void on_shifting_state();
void on_attaching_state();
void on_pause_state();
void on_gameover_state();
void on_exit_state();
void moveleft();
void moveright();
void movedown();
void rotation();

#endif