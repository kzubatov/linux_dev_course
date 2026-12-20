#include <stdlib.h>
#include <check.h>

#include "buf.h"

START_TEST(test_init_free)
{
  float* a = NULL;
  ck_assert_uint_eq(buf_capacity(a), 0);
  ck_assert_uint_eq(buf_size(a), 0);

  buf_push(a, 1.3f);
  ck_assert_uint_eq(buf_size(a), 1);
  ck_assert(a[0] == 1.3f);

  buf_clear(a);
  ck_assert_uint_eq(buf_size(a), 0);
  ck_assert_ptr_nonnull(a);

  buf_free(a);
  ck_assert_ptr_null(a);
}
END_TEST

START_TEST(test_clear_empty)
{
  float* a = NULL;
  buf_clear(a);
  ck_assert_uint_eq(buf_size(a), 0);
  ck_assert_ptr_null(a);
}
END_TEST

START_TEST(test_push)
{
  long* a = NULL;
  for (int i = 0; i < 10000; i++)
    buf_push(a, i);

  ck_assert_uint_eq(buf_size(a), 10000);
  for (int i = 0; i < 10000; i++)
    ck_assert_int_eq(a[i], i);

  buf_free(a);
}
END_TEST

START_TEST(test_grow_trunc)
{
  long* a = NULL;
  buf_grow(a, 1000);
  ck_assert_uint_eq(buf_capacity(a), 1000);
  ck_assert_uint_eq(buf_size(a), 0);

  buf_trunc(a, 100);
  ck_assert_uint_eq(buf_capacity(a), 100);

  buf_push(a, 1);
  buf_push(a, 2);
  buf_push(a, 3);

  buf_trunc(a, 2);

  ck_assert_uint_eq(buf_capacity(a), 2);
  ck_assert_uint_eq(buf_size(a), 2);
  ck_assert_int_eq(a[0], 1);
  ck_assert_int_eq(a[1], 2);

  buf_free(a);
}
END_TEST

START_TEST(test_pop)
{
  float* a = NULL;
  buf_push(a, 1.1f);
  buf_push(a, 1.2f);
  buf_push(a, 1.3f);
  buf_push(a, 1.4f);
  ck_assert_uint_eq(buf_size(a), 4);

  float value = buf_pop(a);
  ck_assert(value == 1.4f);
  buf_trunc(a, 3);
  ck_assert_uint_eq(buf_size(a), 3);

  value = buf_pop(a);
  ck_assert(value == 1.3f);
  value = buf_pop(a);
  ck_assert(value == 1.2f);
  value = buf_pop(a);
  ck_assert(value == 1.1f);
  ck_assert_uint_eq(buf_size(a), 0);
  buf_free(a);
}
END_TEST

int main(void)
{
  Suite* suite = suite_create("libbuf");
  TCase* tc = tcase_create("Buffer");
  tcase_add_test(tc, test_init_free);
  tcase_add_test(tc, test_clear_empty);
  tcase_add_test(tc, test_push);
  tcase_add_test(tc, test_grow_trunc);
  tcase_add_test(tc, test_pop);
  suite_add_tcase(suite, tc);

  SRunner* runner = srunner_create(suite);
  srunner_run_all(runner, CK_NORMAL);
  int failed = srunner_ntests_failed(runner);
  srunner_free(runner);
  return failed;
}
