#include "s21_tests_runner.h"

int main() {
  RunAllTests();
  return 0;
}

void RunAllTests() {
  SRunner *runner = srunner_create(NULL);
  srunner_add_suite(runner, s21_Tetris());
  srunner_run_all(runner, CK_NORMAL);
  srunner_ntests_failed(runner);
  srunner_free(runner);
}

Suite *s21_Tetris() {
  Suite *suite = suite_create("s21_Tetris");
  suite_add_tcase(suite, s21_UserInputTest());
  suite_add_tcase(suite, s21_InitEndGameTest());
  suite_add_tcase(suite, s21_CreateClearFieldTest());
  suite_add_tcase(suite, s21_GamePlayTests());
  return suite;
}