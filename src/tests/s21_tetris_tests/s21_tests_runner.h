#ifndef TESTS_RUN_H
#define TESTS_RUN_H

#include <check.h>

#include "../../brick_game/tetris/s21_tetris.h"

// tests
Suite *s21_Tetris();
TCase *s21_UserInputTest();
TCase *s21_InitEndGameTest();
TCase *s21_CreateClearFieldTest();
TCase *s21_GamePlayTests();

// run tests
void RunAllTests();

#endif
