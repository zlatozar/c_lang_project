#include "logger/log.h"

#include <time.h> /* time, localtime, strftime */

char*
Log_time_now(void)
{
  time_t rawtime;
  time(&rawtime);

  const struct tm* timeinfo = localtime(&rawtime);

  static char buffer[64];
  strftime(buffer, 64, "%Y-%m-%d %H:%M:%S", timeinfo);

  return buffer;
}
