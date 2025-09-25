#include "../s21_tests_runner.h"

START_TEST(test_s21_init_end_game_1) {
  int bool_value = s21_InitGame();
  s21_EndGame();
  ck_assert_int_eq(bool_value, true);
}
END_TEST

TCase *s21_InitEndGameTest() {
  TCase *tcase = tcase_create("s21_InitEndGameTest");

  tcase_add_test(tcase, test_s21_init_end_game_1);

  return tcase;
}