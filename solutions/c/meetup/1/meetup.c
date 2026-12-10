#include "meetup.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static int get_day_of_week(const char *day_of_week) {
  switch (day_of_week[0]) {
  case 'M':
    return 1;
  case 'T':
    return day_of_week[1] == 'u' ? 2 : 4;
  case 'W':
    return 3;
  case 'F':
    return 5;
  case 'S':
    return day_of_week[1] == 'a' ? 6 : 0;
  default:
    return -1;
  }
}

int meetup_day_of_month(unsigned int year, unsigned int month, const char *week,
                        const char *day_of_week) {
  struct tm t = {
      0,
      .tm_year = year - 1900,
      .tm_mon = month - 1,
      .tm_mday = 1,
  };

  mktime(&t);

  int offset = (get_day_of_week(day_of_week) - t.tm_wday + 7) % 7;

  if (strcmp(week, "first") == 0) {
    t.tm_mday += offset;
  } else if (strcmp(week, "second") == 0) {
    t.tm_mday += offset + 7;
  } else if (strcmp(week, "third") == 0) {
    t.tm_mday += offset + 14;
  } else if (strcmp(week, "fourth") == 0) {
    t.tm_mday += offset + 21;
  } else if (strcmp(week, "last") == 0) {
    int orig_month = t.tm_mon;
    t.tm_mday = (t.tm_mday + offset + 28);
    mktime(&t);
    if (t.tm_mon != orig_month) {
      t.tm_mday -= 7;
      mktime(&t);
    }
  } else if (strcmp(week, "teenth") == 0) {
    t.tm_mday += offset;
    while (t.tm_mday < 13) {
      t.tm_mday += 7;
      mktime(&t);
    }
  }

  return t.tm_mday;
}
