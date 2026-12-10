#include "gigasecond.h"

#define GIGASECOND ((time_t)1000000000)

void gigasecond(time_t input, char *output, size_t size) {
  time_t result = input + GIGASECOND;
  struct tm tm_info;

  if (!gmtime_r(&result, &tm_info)) {
    if (size > 0) {
      output[0] = '\0';
    }
    return;
  }
  strftime(output, size, "%F %T", &tm_info);
}
