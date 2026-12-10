#include "clock.h"
#include <stdio.h>
#include <string.h>

const int MINUTES_PER_DAY = 24 * 60;

clock_t clock_create(int hour, int minute) {
  int total_minutes = (hour * 60 + minute) % MINUTES_PER_DAY;
  while (total_minutes < 0) {
    total_minutes += MINUTES_PER_DAY;
  }
  total_minutes %= MINUTES_PER_DAY;
  hour = total_minutes / 60;
  minute = total_minutes % 60;

  clock_t clock;
  snprintf(clock.text, MAX_STR_LEN, "%02d:%02d", hour, minute);
  return clock;
}

clock_t clock_add(clock_t clock, int minute_add) {
  int hour, minute;
  sscanf(clock.text, "%02d:%02d", &hour, &minute);

  return clock_create(hour, minute + minute_add);
}

clock_t clock_subtract(clock_t clock, int minute_subtract) {
  int hour, minute;
  sscanf(clock.text, "%02d:%02d", &hour, &minute);

  return clock_create(hour, minute - minute_subtract);
}

bool clock_is_equal(clock_t a, clock_t b) {
  return strcmp(a.text, b.text) == 0;
}
