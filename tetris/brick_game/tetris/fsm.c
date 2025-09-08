#include "fsm.h"

static tetris_state current_state = START;
static GameInfo_t game;
static UserAction_t action = 8;

static tetramino_pos current_tetramino;
static Tetromino next_tetramino;

static clock_t last_shift_time = 0;
static int shift_interval = 1000;

tetris_state return_state() { return current_state; }
UserAction_t return_action() { return action; }

void set_state(tetris_state state) {
  if (state >= START && state <= EXIT_STATE) current_state = state;
}

void set_action(int user_input) {
  if (user_input == KEY_UP)
    action = Up;
  else if (user_input == KEY_DOWN)
    action = Down;
  else if (user_input == KEY_LEFT)
    action = Left;
  else if (user_input == KEY_RIGHT)
    action = Right;
  else if (user_input == ENTER_KEY)
    action = Start;
  else if (user_input == ESCAPE)
    action = Terminate;
  else if (user_input == PAUSE_KEY)
    action = Pause;
  else if (user_input == SPACE_KEY)
    action = Action;
  else
    action = 8;
}

void userInput(UserAction_t action, int hold) {
  if (hold != 0) return;

  switch (action) {
    case Up:
      break;
    case Down:
      movedown();
      break;
    case Right:
      moveright();
      break;
    case Left:
      moveleft();
      break;
    case Action:
      rotation();
      break;
    case Terminate:
      current_state = EXIT_STATE;
      break;
    case Pause:
      current_state = PAUSE;
      break;
    default:
      break;
  }
}

GameInfo_t updateCurrentState() {
  clock_t current_time = clock() * 1000 / CLOCKS_PER_SEC;
  switch (current_state) {
    case START:
      on_start_state();
      break;
    case SPAWN:
      on_spawn_state();
      break;
    case PAUSE:
      on_pause_state();
      break;
    case MOVING:
      userInput(action, 0);
      if (current_time - last_shift_time >= shift_interval) {
        current_state = SHIFTING;
        last_shift_time = current_time;
      }
      break;
    case SHIFTING:
      on_shifting_state();
      break;
    case ATTACHING:
      on_attaching_state();
      break;
    case GAMEOVER:
      on_gameover_state();
      break;
    case EXIT_STATE:
      on_exit_state();
    default:
      break;
  }
  if (game.field) {
    print_map(&game);
    print_stats(&game);
  }

  return game;
}

void on_start_state() {
  switch (action) {
    case Start:
      gameInfo_init(&game, &shift_interval);
      generate_next_figure(&game, &next_tetramino);
      current_state = SPAWN;
      break;
    case Terminate:
      current_state = EXIT_STATE;
      break;
    default:
      current_state = START;
      break;
  }
}

void on_pause_state() {
  switch (action) {
    case Pause:
      current_state = (current_state == PAUSE) ? MOVING : PAUSE;
      game.pause = !game.pause;
      break;
    case Terminate:
      current_state = EXIT_STATE;
      break;
    default:
      current_state = PAUSE;
      break;
  }
}

void on_spawn_state() {
  current_tetramino.figure = next_tetramino;
  current_tetramino.x = SPAWN_X;
  current_tetramino.y = SPAWN_Y;
  place_figure(&game, current_tetramino);
  generate_next_figure(&game, &next_tetramino);
  print_next_figure(&game);
  current_state = MOVING;
}

void on_shifting_state() {
  if (check_attaching(&game, current_tetramino)) {
    current_state = ATTACHING;
  } else {
    clear_figure(&game, current_tetramino);
    current_tetramino.y++;
    place_figure(&game, current_tetramino);
    current_state = MOVING;
    print_next_figure(&game);
  }
}

void on_attaching_state() {
  if (current_tetramino.y == SPAWN_Y) {
    current_state = GAMEOVER;
  } else {
    assemble_line(&game);
    update_state(&game, &shift_interval);
    current_state = SPAWN;
  }
}

void moveleft() {
  if (!check_collide_left(&game, current_tetramino)) {
    clear_figure(&game, current_tetramino);
    current_tetramino.x--;
    place_figure(&game, current_tetramino);
  }
}

void moveright() {
  if (!check_collide_right(&game, current_tetramino)) {
    clear_figure(&game, current_tetramino);
    current_tetramino.x++;
    place_figure(&game, current_tetramino);
  }
}

void movedown() {
  while (!check_attaching(&game, current_tetramino)) {
    clear_figure(&game, current_tetramino);
    current_tetramino.y++;
    place_figure(&game, current_tetramino);
  }
}

void rotation() {
  if (can_rotate(&game, &current_tetramino)) {
    clear_figure(&game, current_tetramino);
    rotate_matrix(&current_tetramino.figure);
    place_figure(&game, current_tetramino);
  }
}

void on_gameover_state() {
  clear();
  refresh();
  clear_field(&game);
  print_end_message(&game);
  print_overlay();
  save_high_score_if_needed(&game, HIGH_SCORE_INFO);
  current_state = START;
  free_field(&game);
}

void on_exit_state() { free_field(&game); }