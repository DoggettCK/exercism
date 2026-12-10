#include "bob.h"
#include <ctype.h>
#include <stdbool.h>
#include <string.h>

char *hey_bob(char *greeting) {
  bool is_question = false;
  bool all_uppercase = true;
  bool contains_letters = false;

  size_t len = strlen(greeting);

  while (len > 0 && isspace(greeting[len - 1])) {
    len--;
  }

  if (len == 0) {
    return "Fine. Be that way!";
  }

  for (size_t i = 0; i < len; i++) {
    char c = greeting[i];
    if (c >= 'A' && c <= 'Z') {
      all_uppercase &= true;
      contains_letters = true;
    } else if (c >= 'a' && c <= 'z') {
      all_uppercase &= false;
      contains_letters = true;
    }
  }

  if (greeting[len - 1] == '?') {
    is_question = true;
  }

  if (contains_letters && all_uppercase) {
    if (is_question) {
      return "Calm down, I know what I'm doing!";
    } else {
      return "Whoa, chill out!";
    }
  }
  if (is_question) {
    return "Sure.";
  }

  return "Whatever.";
}
