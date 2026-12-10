#include "meetup.h"
#include <string.h>
#include <time.h>

#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

static const char *const WEEKDAYS[] = {
    "Sunday",   "Monday", "Tuesday",  "Wednesday",
    "Thursday", "Friday", "Saturday",
};

static const struct {
  const char *name;
  int start;
} WEEKS[] = {
    {"first", 1}, {"second", 8}, {"third", 15}, {"fourth", 22}, {"teenth", 13},
};

static struct tm normalized_date(int year, int month, int day) {
  struct tm t = {
      .tm_year = year - 1900,
      .tm_mon = month - 1,
      .tm_mday = day,
      .tm_hour = 12,
      .tm_isdst = -1,
  };

  mktime(&t);

  return t;
}

static int weekday_index(const char *name) {
  for (size_t i = 0; i < ARRAY_LEN(WEEKDAYS); i++) {
    if (strcmp(name, WEEKDAYS[i]) == 0) {
      return i;
    }
  }

  return -1;
}

static int window_start(int year, int month, const char *week) {
  for (size_t i = 0; i < ARRAY_LEN(WEEKS); i++) {
    if (strcmp(week, WEEKS[i].name) == 0) {
      return WEEKS[i].start;
    }
  }

  if (strcmp(week, "last") == 0) {
    int days_in_month = normalized_date(year, month + 1, 0).tm_mday;
    return days_in_month - 6;
  }

  return -1;
}

int meetup_day_of_month(unsigned int year, unsigned int month, const char *week,
                        const char *day_of_week) {
  int target = weekday_index(day_of_week);
  int start = window_start((int)year, (int)month, week);

  if (target < 0 || start < 0) {
    return 0;
  }

  int start_wday = normalized_date((int)year, (int)month, start).tm_wday;

  return start + (target - start_wday + 7) % 7;
}
