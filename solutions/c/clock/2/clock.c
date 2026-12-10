#include "clock.h"
#include <stdio.h>
#include <string.h>

enum { MINUTES_PER_HOUR = 60, MINUTES_PER_DAY = 24 * MINUTES_PER_HOUR };

clock_t clock_create(int hour, int minute) {
  int total_minutes = (hour * MINUTES_PER_HOUR + minute) % MINUTES_PER_DAY;
  if (total_minutes < 0) {
    total_minutes += MINUTES_PER_DAY;
  }

  clock_t clock;
  snprintf(clock.text, MAX_STR_LEN, "%02d:%02d",
           total_minutes / MINUTES_PER_HOUR, total_minutes % MINUTES_PER_HOUR);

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
