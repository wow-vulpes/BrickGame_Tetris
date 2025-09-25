#include "../s21_tests_runner.h"

START_TEST(test_s21_create_clear_field_1) {
  int **field = NULL;
  s21_CreateField(&field, FIELD_HEIGHT, FIELD_WIDTH);
  ck_assert_ptr_nonnull(field);
  s21_ClearField(field, FIELD_HEIGHT, FIELD_WIDTH);
  if (field) {
    ck_assert_int_eq(field[0][0], 0);
    free(field);
  }
}
END_TEST

TCase *s21_CreateClearFieldTest() {
  TCase *tcase = tcase_create("s21_CreateClearFieldTest");

  tcase_add_test(tcase, test_s21_create_clear_field_1);

  return tcase;
}