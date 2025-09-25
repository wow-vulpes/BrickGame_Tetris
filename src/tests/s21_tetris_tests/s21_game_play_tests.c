#include "s21_tests_runner.h"

// Right (x++)
START_TEST(test_s21_game_play_test_1) {
  if (s21_InitGame()) {
    userInput(Start, true);
    updateCurrentState();

    userInput(Start, false);
    updateCurrentState();

    TetrisInfo *tetris = NULL;
    s21_UpdateInfo(&tetris);

    int start = tetris->current_figure.place.x;

    userInput(Right, true);
    updateCurrentState();

    ck_assert_int_eq(start + 1, tetris->current_figure.place.x);

    s21_EndGame();
  }
}
END_TEST

// Rotation (rotation_position++)
START_TEST(test_s21_game_play_test_2) {
  if (s21_InitGame()) {
    userInput(Start, true);
    updateCurrentState();

    TetrisInfo *tetris = NULL;
    s21_UpdateInfo(&tetris);

    // с запасом, чтобы дало повернуть, если фигура длинная
    for (int i = 0; i < 3; i++) {
      userInput(Down, true);
      updateCurrentState();
    }

    int rotation_position = tetris->current_figure.rotation_position;

    userInput(Action, true);
    updateCurrentState();

    if (rotation_position != kForth) {
      ck_assert_int_eq(rotation_position + 1,
                       tetris->current_figure.rotation_position);
    } else {
      ck_assert_int_eq(kFirst, tetris->current_figure.rotation_position);
    }

    s21_EndGame();
  }
}
END_TEST

// Timer (y++)
START_TEST(test_s21_game_play_test_3) {
  if (s21_InitGame()) {
    userInput(Start, true);
    updateCurrentState();

    userInput(Start, false);
    updateCurrentState();

    TetrisInfo *tetris = NULL;
    s21_UpdateInfo(&tetris);

    int start_y = tetris->current_figure.place.y;

    long long reserve_start_ms = tetris->start_ms;
    while (reserve_start_ms == tetris->start_ms) {
      userInput(Left, false);
      updateCurrentState();
    }

    ck_assert_int_eq(start_y + 1, tetris->current_figure.place.y);

    s21_EndGame();
  }
}
END_TEST

// Left, Reposition
START_TEST(test_s21_game_play_test_4) {
  if (s21_InitGame()) {
    userInput(Start, true);
    updateCurrentState();

    userInput(Start, false);
    updateCurrentState();

    TetrisInfo *tetris = NULL;
    s21_UpdateInfo(&tetris);

    Templates template = s21_CreateTemplates(&tetris->current_figure);

    int old_x;
    do {
      old_x = tetris->current_figure.place.x;

      userInput(Left, true);
      updateCurrentState();

    } while (
        !s21_OutOfBoundary(old_x, tetris->current_figure.place.y, &template));

    ck_assert_int_eq(
        false, s21_OutOfBoundary(tetris->current_figure.place.x,
                                 tetris->current_figure.place.y, &template));

    s21_EndGame();
  }
}
END_TEST

// Bottom collision
START_TEST(test_s21_game_play_test_5) {
  if (s21_InitGame()) {
    userInput(Start, true);
    updateCurrentState();

    // Spawn
    userInput(Start, false);
    updateCurrentState();

    TetrisInfo *tetris = NULL;
    s21_UpdateInfo(&tetris);

    while (tetris->game_status != kCollided) {
      userInput(Down, true);
      updateCurrentState();
    }

    int collision =
        s21_IsCollision(&tetris->game_info, &tetris->current_figure);

    ck_assert_int_eq(kBottomCollision, collision);

    s21_EndGame();
  }
}
END_TEST

// Top collision, game over
START_TEST(test_s21_game_play_test_6) {
  if (s21_InitGame()) {
    userInput(Start, true);
    updateCurrentState();

    userInput(Start, false);
    updateCurrentState();

    TetrisInfo *tetris = NULL;
    s21_UpdateInfo(&tetris);

    for (int i = 0; i < FIELD_HEIGHT; i++) {
      tetris->game_info.field[i][0] = kBoundary;
    }

    updateCurrentState();

    int collision =
        s21_IsCollision(&tetris->game_info, &tetris->current_figure);

    ck_assert_int_eq(kTopCollision, collision);

    s21_CollisionProcess(tetris);

    ck_assert_int_eq(kGameOver, tetris->game_status);

    updateCurrentState();

    ck_assert_int_eq(0, tetris->game_info.level);
    ck_assert_int_eq(0, tetris->game_info.speed);

    s21_EndGame();
  }
}
END_TEST

// Line's filled, level up
START_TEST(test_s21_game_play_test_7) {
  if (s21_InitGame()) {
    userInput(Start, true);
    updateCurrentState();

    userInput(Start, false);
    updateCurrentState();

    TetrisInfo *tetris = NULL;
    s21_UpdateInfo(&tetris);

    int start_level = tetris->game_info.level;
    int start_speed = tetris->game_info.speed;

    for (int i = 0; i < FIELD_WIDTH; i++) {
      if (i != 5) {
        tetris->game_info.field[FIELD_HEIGHT - 1][i] = kBoundary;
        tetris->game_info.field[FIELD_HEIGHT - 2][i] = kBoundary;
        tetris->game_info.field[FIELD_HEIGHT - 3][i] = kBoundary;
      }
    }

    tetris->game_status = kCollided;
    tetris->current_figure.place.x = 5;
    tetris->current_figure.place.y = FIELD_HEIGHT - 2;
    tetris->current_figure.type = kI;
    tetris->current_figure.rotation_position = kForth;
    updateCurrentState();

    printf("%d level\n %d speed\n %d score\n", tetris->game_info.level,
           tetris->game_info.speed, tetris->game_info.score);

    ck_assert_int_eq(start_level + 1, tetris->game_info.level);
    ck_assert_int_eq(start_speed + 1, tetris->game_info.speed);
    ck_assert_int_eq(700, tetris->game_info.score);

    s21_EndGame();
  }
}
END_TEST

TCase *s21_GamePlayTests() {
  TCase *tcase = tcase_create("s21_GamePlayTests");

  tcase_add_test(tcase, test_s21_game_play_test_1);
  tcase_add_test(tcase, test_s21_game_play_test_2);
  tcase_add_test(tcase, test_s21_game_play_test_3);
  tcase_add_test(tcase, test_s21_game_play_test_4);
  tcase_add_test(tcase, test_s21_game_play_test_5);
  tcase_add_test(tcase, test_s21_game_play_test_6);
  tcase_add_test(tcase, test_s21_game_play_test_7);

  return tcase;
}