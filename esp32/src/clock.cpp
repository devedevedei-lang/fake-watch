#include "clock.h"

// #include <stdlib.h>
#include <sys/time.h>

void clockBegin()
{
  setenv("TZ", "JST-9", 1);
  tzset();
}

// 2024-01-01 00:00:00 UTC
static constexpr time_t MIN_VALID_EPOCH = 1704067200;

bool clockSetEpoch(time_t epoch)
{
  if (epoch < MIN_VALID_EPOCH)
  {
    return false;
  }
  struct timeval tv = {.tv_sec = epoch, .tv_usec = 0};
  settimeofday(&tv, nullptr);
  return true;
}

void clockFormatTime(char *buf, size_t len)
{
  time_t now = time(nullptr);
  struct tm t;
  localtime_r(&now, &t);
  strftime(buf, len, "%H:%M:%S", &t);
}
