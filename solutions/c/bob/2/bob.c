#include "bob.h"
#include <ctype.h>
#include <stdbool.h>
#include <string.h>

char *hey_bob(char *greeting) {
  size_t len = strlen(greeting);

  while (len > 0 && isspace(greeting[len - 1])) {
    len--;
  }

  if (len == 0) {
    return "Fine. Be that way!";
  }
  bool has_upper = false;
  bool has_lower = false;

  for (size_t i = 0; i < len; i++) {
    unsigned char c = greeting[i];
    if (c >= 'A' && c <= 'Z') {
      has_upper = true;
    } else if (c >= 'a' && c <= 'z') {
      has_lower = true;
    }
  }

  bool is_question = greeting[len - 1] == '?';
  bool is_shouting = has_upper && !has_lower;

  if (is_shouting && is_question) {
    return "Calm down, I know what I'm doing!";
  }

  if (is_shouting) {
    return "Whoa, chill out!";
  }

  if (is_question) {
    return "Sure.";
  }

  return "Whatever.";
}
