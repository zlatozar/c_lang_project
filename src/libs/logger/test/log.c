#include "logger/log.h"

#include <string.h>    /* strlen */

#include <greatest.h>

/* Format "%Y-%m-%d %H:%M:%S" gives "2026-12-01 10:15:30". */
#define TIME_NOW_LENGTH 19

/* __________________________________________________________________________ */

TEST time_now_has_fixed_format(void)
{
  char* now = Log_time_now();

  ASSERT_EQ(TIME_NOW_LENGTH, strlen(now));
  ASSERT_EQ('-', now[4]);
  ASSERT_EQ('-', now[7]);
  ASSERT_EQ(' ', now[10]);
  ASSERT_EQ(':', now[13]);
  ASSERT_EQ(':', now[16]);

  PASS();
}

TEST log_macros_compile_and_run(void)
{
  Log_error("error message %d", 1);
  Log_debug("debug message %s", "two");

  PASS();
}

GREATEST_MAIN_DEFS();
int main(int argc, char** argv)
{
  GREATEST_MAIN_BEGIN();
  RUN_TEST(time_now_has_fixed_format);
  RUN_TEST(log_macros_compile_and_run);
  GREATEST_MAIN_END();
}
