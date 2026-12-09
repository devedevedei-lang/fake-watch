#include "clock.h"

// #include <stdlib.h>
#include <sys/time.h>

void clockBegin()
{
  setenv("TZ", "JST-9", 1);
  tzset();
}

void clockSetEpoch(time_t epoch)
{
  struct timeval tv = {.tv_sec = epoch, .tv_usec = 0};
  settimeofday(&tv, nullptr);
}

void clockFormatTime(char *buf, size_t len)
{
  time_t now = time(nullptr);
  struct tm t;
  localtime_r(&now, &t);
  strftime(buf, len, "%H:%M:%S", &t);
}
