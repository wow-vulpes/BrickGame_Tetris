#include "../s21_tests_runner.h"

START_TEST(test_s21_user_input_1) {
  userInput(Start, true);
  TetrisInfo *info = NULL;
  s21_UpdateInfo(&info);

  ck_assert_int_eq(Start, info->action);
  ck_assert_int_eq(true, info->hold);
}
END_TEST

TCase *s21_UserInputTest() {
  TCase *tcase = tcase_create("s21_UserInputTest");

  tcase_add_test(tcase, test_s21_user_input_1);

  return tcase;
}