#include "test.h"

START_TEST(test_gameInfo_init) {
  GameInfo_t game;
  int shift_interval;
  gameInfo_init(&game, &shift_interval);
  ck_assert_int_eq(game.speed, 100);
  ck_assert_int_eq(game.level, 1);
  ck_assert_int_eq(game.score, 0);
  ck_assert_int_eq(game.pause, FALSE);
  ck_assert_int_eq(game.high_score, load_high_score(HIGH_SCORE_INFO));

  for (int i = 0; i < ROWS_MAP; i++) {
    for (int j = 0; j < COLS_MAP; j++) {
      ck_assert_int_eq(game.field[i][j], 0);
    }
  }

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      ck_assert_int_eq(game.next[i][j], 0);
    }
  }
  free_field(&game);
}
END_TEST

START_TEST(test_rotate_matrix_1) {
  Tetromino tet = TETROMINOES[0];
  rotate_matrix(&tet);
  int figure[4][4] = {{0, 1, 0}, {0, 1, 0}, {0, 1, 0}, {0, 1, 0}};
  for (int i = 0; i < tet.height; i++) {
    for (int j = 0; j < tet.width; j++) {
      ck_assert_int_eq(tet.shape[i][j], figure[i][j]);
    }
  }
}
END_TEST

START_TEST(test_rotate_matrix_2) {
  Tetromino tet = TETROMINOES[1];
  rotate_matrix(&tet);
  int figure[4][4] = {{0, 1, 0}, {0, 1, 0}, {1, 1, 0}};
  for (int i = 0; i < tet.height; i++) {
    for (int j = 0; j < tet.width; j++) {
      ck_assert_int_eq(tet.shape[i][j], figure[i][j]);
    }
  }
}
END_TEST

START_TEST(test_place_figure) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = SPAWN_X;
  tet.y = SPAWN_Y;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);

  for (int i = 0; i < tet.figure.height; i++) {
    for (int j = 0; j < tet.figure.width; j++) {
      if (game.field[i + SPAWN_Y][j + SPAWN_X]) {
        ck_assert_int_eq(game.field[i + SPAWN_Y][j + SPAWN_X],
                         TETROMINOES[0].color);
      } else {
        ck_assert_int_eq(game.field[i + SPAWN_Y][j + SPAWN_X],
                         TETROMINOES[0].shape[i][j]);
      }
    }
  }
  free_field(&game);
}
END_TEST

START_TEST(test_clear_figure) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = SPAWN_X;
  tet.y = SPAWN_Y;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);

  for (int i = 0; i < tet.figure.height; i++) {
    for (int j = 0; j < tet.figure.width; j++) {
      if (game.field[i + SPAWN_Y][j + SPAWN_X]) {
        ck_assert_int_eq(game.field[i + SPAWN_Y][j + SPAWN_X],
                         TETROMINOES[0].color);
      } else {
        ck_assert_int_eq(game.field[i + SPAWN_Y][j + SPAWN_X],
                         TETROMINOES[0].shape[i][j]);
      }
    }
  }

  clear_figure(&game, tet);

  for (int i = 0; i < tet.figure.height; i++) {
    for (int j = 0; j < tet.figure.width; j++) {
      ck_assert_int_eq(game.field[i + SPAWN_Y][j + SPAWN_X], 0);
    }
  }
  free_field(&game);
}
END_TEST

START_TEST(test_can_rotate_matrix_1) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = SPAWN_X;
  tet.y = SPAWN_Y;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);

  ck_assert_int_eq(can_rotate(&game, &tet), TRUE);

  free_field(&game);
}
END_TEST

START_TEST(test_can_rotate_matrix_2) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[1];
  tet.x = SPAWN_X;
  tet.y = SPAWN_Y;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);

  ck_assert_int_eq(can_rotate(&game, &tet), TRUE);

  free_field(&game);
}
END_TEST

START_TEST(test_can_rotate_matrix_3) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = SPAWN_X + 6;
  tet.y = SPAWN_Y;

  gameInfo_init(&game, &shift_interval);
  rotate_matrix(&tet.figure);
  place_figure(&game, tet);

  ck_assert_int_eq(can_rotate(&game, &tet), FALSE);

  free_field(&game);
}
END_TEST

START_TEST(test_can_rotate_matrix_4) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[1];
  tet.x = SPAWN_X + 6;
  tet.y = SPAWN_Y;

  gameInfo_init(&game, &shift_interval);
  rotate_matrix(&tet.figure);
  place_figure(&game, tet);

  ck_assert_int_eq(can_rotate(&game, &tet), FALSE);

  free_field(&game);
}
END_TEST

START_TEST(test_clear_field) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[1];
  tet.x = SPAWN_X;
  tet.y = SPAWN_Y;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);
  clear_field(&game);

  for (int i = 0; i < ROWS_MAP; i++) {
    for (int j = 0; j < COLS_MAP; j++) {
      ck_assert_int_eq(game.field[i][j], 0);
    }
  }

  free_field(&game);
}
END_TEST

START_TEST(test_check_attaching_1) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = SPAWN_X;
  tet.y = SPAWN_Y;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);

  ck_assert_int_eq(check_attaching(&game, tet), FALSE);

  free_field(&game);
}
END_TEST

START_TEST(test_check_attaching_2) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = SPAWN_X;
  tet.y = ROWS_MAP - 2;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);

  ck_assert_int_eq(check_attaching(&game, tet), TRUE);

  free_field(&game);
}
END_TEST

START_TEST(test_check_attaching_3) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = 5;
  tet.y = SPAWN_Y;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);

  ck_assert_int_eq(check_attaching(&game, tet), FALSE);

  free_field(&game);
}
END_TEST

START_TEST(test_check_attaching_4) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = SPAWN_X;
  tet.y = SPAWN_Y;

  tetramino_pos test;
  test.figure = TETROMINOES[0];
  test.x = SPAWN_X;
  test.y = SPAWN_Y + 1;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);
  place_figure(&game, test);
  ck_assert_int_eq(check_attaching(&game, tet), TRUE);

  free_field(&game);
}
END_TEST

START_TEST(test_check_collide_left_1) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = SPAWN_X;
  tet.y = SPAWN_Y;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);

  ck_assert_int_eq(check_collide_left(&game, tet), FALSE);

  free_field(&game);
}
END_TEST

START_TEST(test_check_collide_left_2) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = SPAWN_X;
  tet.y = ROWS_MAP - 2;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);

  ck_assert_int_eq(check_collide_left(&game, tet), FALSE);

  free_field(&game);
}
END_TEST

START_TEST(test_check_collide_left_3) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = 0;
  tet.y = SPAWN_Y;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);

  ck_assert_int_eq(check_collide_left(&game, tet), TRUE);

  free_field(&game);
}
END_TEST

START_TEST(test_check_collide_left_4) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = SPAWN_X;
  tet.y = SPAWN_Y;

  tetramino_pos test;
  test.figure = TETROMINOES[0];
  test.x = SPAWN_X;
  test.y = SPAWN_Y + 1;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);
  place_figure(&game, test);

  ck_assert_int_eq(check_collide_left(&game, tet), FALSE);

  free_field(&game);
}
END_TEST

START_TEST(test_check_collide_left_5) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = SPAWN_X + 1;
  tet.y = SPAWN_Y;

  tetramino_pos test;
  test.figure = TETROMINOES[0];
  test.x = 0;
  test.y = SPAWN_Y;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);
  place_figure(&game, test);

  ck_assert_int_eq(check_collide_left(&game, tet), TRUE);

  free_field(&game);
}
END_TEST

START_TEST(test_check_collide_right_1) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = SPAWN_X;
  tet.y = SPAWN_Y;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);

  ck_assert_int_eq(check_collide_right(&game, tet), FALSE);

  free_field(&game);
}
END_TEST

START_TEST(test_check_collide_right_2) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = SPAWN_X;
  tet.y = ROWS_MAP - 2;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);

  ck_assert_int_eq(check_collide_right(&game, tet), FALSE);

  free_field(&game);
}
END_TEST

START_TEST(test_check_collide_right_3) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = 6;
  tet.y = SPAWN_Y;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);

  ck_assert_int_eq(check_collide_right(&game, tet), TRUE);

  free_field(&game);
}
END_TEST

START_TEST(test_check_collide_right_4) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = SPAWN_X;
  tet.y = SPAWN_Y;

  tetramino_pos test;
  test.figure = TETROMINOES[0];
  test.x = SPAWN_X;
  test.y = SPAWN_Y + 1;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);
  place_figure(&game, test);

  ck_assert_int_eq(check_collide_right(&game, tet), FALSE);

  free_field(&game);
}
END_TEST

START_TEST(test_check_collide_right_5) {
  GameInfo_t game;
  tetramino_pos tet;
  int shift_interval;
  tet.figure = TETROMINOES[0];
  tet.x = 0;
  tet.y = SPAWN_Y;

  tetramino_pos test;
  test.figure = TETROMINOES[0];
  test.x = 4;
  test.y = SPAWN_Y;

  gameInfo_init(&game, &shift_interval);
  place_figure(&game, tet);
  place_figure(&game, test);

  ck_assert_int_eq(check_collide_right(&game, tet), TRUE);

  free_field(&game);
}
END_TEST

START_TEST(test_assemble_line_1) {
  GameInfo_t game;
  int shift_interval;

  gameInfo_init(&game, &shift_interval);
  assemble_line(&game);

  for (int i = 0; i < ROWS_MAP; i++) {
    for (int j = 0; j < COLS_MAP; j++) {
      ck_assert_int_eq(game.field[i][j], 0);
    }
  }

  ck_assert_int_eq(game.score, 0);

  free_field(&game);
}
END_TEST

START_TEST(test_assemble_line_2) {
  GameInfo_t game;
  int shift_interval;

  gameInfo_init(&game, &shift_interval);
  for (int j = 0; j < COLS_MAP; j++) {
    game.field[3][j] = 1;
  }
  assemble_line(&game);

  for (int i = 0; i < ROWS_MAP; i++) {
    for (int j = 0; j < COLS_MAP; j++) {
      ck_assert_int_eq(game.field[i][j], 0);
    }
  }

  ck_assert_int_eq(game.score, 100);

  free_field(&game);
}
END_TEST

START_TEST(test_assemble_line_3) {
  GameInfo_t game;
  int shift_interval;

  gameInfo_init(&game, &shift_interval);
  for (int j = 0; j < COLS_MAP; j++) {
    game.field[3][j] = 1;
    game.field[4][j] = 1;
  }
  assemble_line(&game);

  for (int i = 0; i < ROWS_MAP; i++) {
    for (int j = 0; j < COLS_MAP; j++) {
      ck_assert_int_eq(game.field[i][j], 0);
    }
  }

  ck_assert_int_eq(game.score, 300);

  free_field(&game);
}
END_TEST

START_TEST(test_assemble_line_4) {
  GameInfo_t game;
  int shift_interval;

  gameInfo_init(&game, &shift_interval);
  for (int j = 0; j < COLS_MAP; j++) {
    game.field[3][j] = 1;
    game.field[4][j] = 1;
    game.field[5][j] = 1;
  }
  assemble_line(&game);

  for (int i = 0; i < ROWS_MAP; i++) {
    for (int j = 0; j < COLS_MAP; j++) {
      ck_assert_int_eq(game.field[i][j], 0);
    }
  }

  ck_assert_int_eq(game.score, 700);

  free_field(&game);
}
END_TEST

START_TEST(test_assemble_line_5) {
  GameInfo_t game;
  int shift_interval;

  gameInfo_init(&game, &shift_interval);
  for (int j = 0; j < COLS_MAP; j++) {
    game.field[3][j] = 1;
    game.field[4][j] = 1;
    game.field[5][j] = 1;
    game.field[6][j] = 1;
  }
  assemble_line(&game);

  for (int i = 0; i < ROWS_MAP; i++) {
    for (int j = 0; j < COLS_MAP; j++) {
      ck_assert_int_eq(game.field[i][j], 0);
    }
  }

  ck_assert_int_eq(game.score, 1500);

  free_field(&game);
}
END_TEST

START_TEST(test_assemble_line_6) {
  GameInfo_t game;
  int shift_interval;

  gameInfo_init(&game, &shift_interval);
  for (int j = 0; j < COLS_MAP; j++) {
    game.field[3][j] = 1;
    game.field[4][j] = 1;
    game.field[5][j] = 1;
    game.field[6][j] = 1;
  }

  game.field[6][0] = 0;

  assemble_line(&game);

  for (int i = 3; i < 6; i++) {
    for (int j = 0; j < COLS_MAP; j++) {
      ck_assert_int_eq(game.field[i][j], 0);
    }
  }

  for (int j = 1; j < COLS_MAP; j++) {
    ck_assert_int_eq(game.field[6][j], 1);
  }
  ck_assert_int_eq(game.field[6][0], 0);

  ck_assert_int_eq(game.score, 700);

  free_field(&game);
}
END_TEST

START_TEST(test_assemble_line_7) {
  GameInfo_t game;
  int shift_interval;

  gameInfo_init(&game, &shift_interval);
  for (int j = 0; j < COLS_MAP; j++) {
    game.field[3][j] = 1;
    game.field[4][j] = 1;
    game.field[5][j] = 1;
    game.field[6][j] = 1;
  }

  game.field[6][0] = 0;
  game.field[3][0] = 0;

  assemble_line(&game);

  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < COLS_MAP; j++) {
      ck_assert_int_eq(game.field[i][j], 0);
    }
  }

  for (int j = 1; j < COLS_MAP; j++) {
    ck_assert_int_eq(game.field[6][j], 1);
  }
  ck_assert_int_eq(game.field[6][0], 0);

  for (int j = 1; j < COLS_MAP; j++) {
    ck_assert_int_eq(game.field[5][j], 1);
  }
  ck_assert_int_eq(game.field[5][0], 0);

  ck_assert_int_eq(game.score, 300);

  free_field(&game);
}
END_TEST

START_TEST(test_update_state_1) {
  GameInfo_t game;
  int shift_interval;

  gameInfo_init(&game, &shift_interval);
  update_state(&game, &shift_interval);

  ck_assert_int_eq(game.level, 1);
  ck_assert_int_eq(game.speed, 100);
  ck_assert_int_eq(shift_interval, 940);

  free_field(&game);
}
END_TEST

START_TEST(test_update_state_2) {
  GameInfo_t game;
  int shift_interval;

  gameInfo_init(&game, &shift_interval);
  game.score = 600;
  update_state(&game, &shift_interval);

  ck_assert_int_eq(game.level, 2);
  ck_assert_int_eq(game.speed, 200);
  ck_assert_int_eq(shift_interval, 880);

  free_field(&game);
}
END_TEST

START_TEST(test_update_state_3) {
  GameInfo_t game;
  int shift_interval;

  gameInfo_init(&game, &shift_interval);
  game.score = 4980;
  update_state(&game, &shift_interval);

  ck_assert_int_eq(game.level, 9);
  ck_assert_int_eq(game.speed, 900);
  ck_assert_int_eq(shift_interval, 460);

  free_field(&game);
}
END_TEST

START_TEST(test_update_state_4) {
  GameInfo_t game;
  int shift_interval;

  gameInfo_init(&game, &shift_interval);

  game.score = 700;
  update_state(&game, &shift_interval);
  game.score = 743500;
  update_state(&game, &shift_interval);

  ck_assert_int_eq(game.level, 10);
  ck_assert_int_eq(game.speed, 1000);
  ck_assert_int_eq(shift_interval, 400);

  free_field(&game);
}
END_TEST

START_TEST(test_return_action) { ck_assert_int_eq(return_action(), 8); }
END_TEST

START_TEST(test_set_action_1) {
  set_action(SPACE_KEY);
  ck_assert_int_eq(return_action(), Action);
}
END_TEST

START_TEST(test_set_action_2) {
  set_action(PAUSE_KEY);
  ck_assert_int_eq(return_action(), Pause);
}
END_TEST

START_TEST(test_set_action_3) {
  set_action(KEY_LEFT);
  ck_assert_int_eq(return_action(), Left);
}
END_TEST

START_TEST(test_set_action_4) {
  set_action(1234);
  ck_assert_int_eq(return_action(), 8);
}
END_TEST

START_TEST(test_set_state) {
  set_state(PAUSE);
  ck_assert_int_eq(return_state(), PAUSE);
}
END_TEST

START_TEST(test_gui) {
  GameInfo_t game;
  int time = 0;
  gameInfo_init(&game, &time);
  print_rectangle(0, 1, 0, 1);
  print_overlay();
  print_start_message();
  print_end_message();
  print_map(&game);
  print_next_figure(&game);
  print_stats(&game);
  init_tetris_colors();
  free_field(&game);
}
END_TEST

START_TEST(test_fsm_1) {
  set_state(START);
  set_action(ENTER_KEY);
  ck_assert_int_eq(return_state(), START);
  updateCurrentState();
  ck_assert_int_eq(return_action(), Start);
  ck_assert_int_eq(return_state(), SPAWN);
  updateCurrentState();
  ck_assert_int_eq(return_action(), Start);
  ck_assert_int_eq(return_state(), MOVING);
  set_action(KEY_LEFT);
  ck_assert_int_eq(return_action(), Left);
  ck_assert_int_eq(return_state(), MOVING);
  updateCurrentState();
  set_action(KEY_UP);
  ck_assert_int_eq(return_action(), Up);
  ck_assert_int_eq(return_state(), MOVING);
  updateCurrentState();
  set_action(KEY_RIGHT);
  ck_assert_int_eq(return_action(), Right);
  ck_assert_int_eq(return_state(), MOVING);
  updateCurrentState();
  set_action(SPACE_KEY);
  ck_assert_int_eq(return_action(), Action);
  ck_assert_int_eq(return_state(), MOVING);
  updateCurrentState();
  set_action(KEY_DOWN);
  ck_assert_int_eq(return_action(), Down);
  ck_assert_int_eq(return_state(), MOVING);
  updateCurrentState();

  for (int i = 0; i < 1000000; i++) {
    updateCurrentState();
  }
  set_action(ENTER_KEY);
  userInput(return_action(), 0);
  updateCurrentState();
  set_action(PAUSE_KEY);
  ck_assert_int_eq(return_action(), Pause);
  userInput(return_action(), 0);
  ck_assert_int_eq(return_state(), PAUSE);
  updateCurrentState();
  set_action(PAUSE_KEY);
  ck_assert_int_eq(return_action(), Pause);
  ck_assert_int_eq(return_state(), MOVING);
  updateCurrentState();

  set_action(KEY_DOWN);
  updateCurrentState();
  set_action(KEY_DOWN);
  updateCurrentState();
  set_action(KEY_DOWN);
  updateCurrentState();
  set_action(KEY_DOWN);
  updateCurrentState();
  set_action(KEY_DOWN);
  updateCurrentState();
  set_action(KEY_DOWN);
  updateCurrentState();
  set_action(KEY_DOWN);
  updateCurrentState();
  set_action(KEY_DOWN);
  updateCurrentState();
  set_action(KEY_DOWN);
  updateCurrentState();

  set_action(ESCAPE);
  ck_assert_int_eq(return_action(), Terminate);
  userInput(return_action(), 0);
  ck_assert_int_eq(return_state(), EXIT_STATE);
  updateCurrentState();
}
END_TEST

START_TEST(test_fsm_2) {
  set_action(ENTER_KEY);
  set_state(START);
  userInput(return_action(), 0);
  ck_assert_int_eq(return_state(), START);
  ck_assert_int_eq(return_action(), Start);
  updateCurrentState();
  updateCurrentState();
  on_gameover_state();
  ck_assert_int_eq(return_state(), START);
}
END_TEST

START_TEST(test_fsm_3) {
  set_action(8);
  set_state(START);
  set_action(ESCAPE);
  updateCurrentState();
  ck_assert_int_eq(return_state(), EXIT_STATE);
  ck_assert_int_eq(return_action(), Terminate);
}
END_TEST

START_TEST(test_fsm_4) {
  set_action(8);
  set_state(START);
  updateCurrentState();
  ck_assert_int_eq(return_state(), START);
  ck_assert_int_eq(return_action(), 8);
}
END_TEST

START_TEST(test_fsm_5) {
  set_action(8);
  set_state(PAUSE);
  set_action(ESCAPE);
  updateCurrentState();
  ck_assert_int_eq(return_state(), EXIT_STATE);
  ck_assert_int_eq(return_action(), Terminate);
}
END_TEST

Suite *test_tetris() {
  Suite *s = suite_create("\033[33m TEST TETRIS \033[0m");
  TCase *tc = tcase_create("\033[31m test TETRIS \033[0m");

  tcase_add_test(tc, test_gameInfo_init);
  tcase_add_test(tc, test_rotate_matrix_1);
  tcase_add_test(tc, test_rotate_matrix_2);
  tcase_add_test(tc, test_place_figure);
  tcase_add_test(tc, test_clear_figure);
  tcase_add_test(tc, test_can_rotate_matrix_1);
  tcase_add_test(tc, test_can_rotate_matrix_2);
  tcase_add_test(tc, test_can_rotate_matrix_3);
  tcase_add_test(tc, test_can_rotate_matrix_4);
  tcase_add_test(tc, test_clear_field);
  tcase_add_test(tc, test_check_attaching_1);
  tcase_add_test(tc, test_check_attaching_2);
  tcase_add_test(tc, test_check_attaching_3);
  tcase_add_test(tc, test_check_attaching_4);
  tcase_add_test(tc, test_check_collide_left_1);
  tcase_add_test(tc, test_check_collide_left_2);
  tcase_add_test(tc, test_check_collide_left_3);
  tcase_add_test(tc, test_check_collide_left_4);
  tcase_add_test(tc, test_check_collide_left_5);
  tcase_add_test(tc, test_check_collide_right_1);
  tcase_add_test(tc, test_check_collide_right_2);
  tcase_add_test(tc, test_check_collide_right_3);
  tcase_add_test(tc, test_check_collide_right_4);
  tcase_add_test(tc, test_check_collide_right_5);
  tcase_add_test(tc, test_assemble_line_1);
  tcase_add_test(tc, test_assemble_line_2);
  tcase_add_test(tc, test_assemble_line_3);
  tcase_add_test(tc, test_assemble_line_4);
  tcase_add_test(tc, test_assemble_line_5);
  tcase_add_test(tc, test_assemble_line_6);
  tcase_add_test(tc, test_assemble_line_7);
  tcase_add_test(tc, test_update_state_1);
  tcase_add_test(tc, test_update_state_2);
  tcase_add_test(tc, test_update_state_3);
  tcase_add_test(tc, test_update_state_4);
  tcase_add_test(tc, test_set_action_1);
  tcase_add_test(tc, test_set_action_2);
  tcase_add_test(tc, test_set_action_3);
  tcase_add_test(tc, test_set_action_4);
  tcase_add_test(tc, test_set_state);
  tcase_add_test(tc, test_return_action);
  tcase_add_test(tc, test_gui);
  tcase_add_test(tc, test_fsm_1);
  tcase_add_test(tc, test_fsm_2);
  tcase_add_test(tc, test_fsm_3);
  tcase_add_test(tc, test_fsm_4);
  tcase_add_test(tc, test_fsm_5);

  suite_add_tcase(s, tc);
  return s;
}