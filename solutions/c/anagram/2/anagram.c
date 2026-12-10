#include "anagram.h"
#include <ctype.h>
#include <stdbool.h>
#include <string.h>

#define ALPHABET_SIZE 26

static bool is_anagram(const char *subject, const char *candidate) {
  size_t len = strlen(subject);

  if (len != strlen(candidate)) {
    return false;
  }

  int counts[ALPHABET_SIZE] = {0};
  bool identical = true;

  for (size_t i = 0; i < len; i++) {
    int s = tolower((unsigned char)subject[i]);
    int c = tolower((unsigned char)candidate[i]);
    identical = identical && (s == c);

    if (s >= 'a' && s <= 'z') {
      counts[s - 'a']++;
    }

    if (c >= 'a' && c <= 'z') {
      counts[c - 'a']--;
    }
  }

  if (identical) {
    return false;
  }

  for (int i = 0; i < ALPHABET_SIZE; i++) {
    if (counts[i] != 0) {
      return false;
    }
  }

  return true;
}

void find_anagrams(const char *subject, struct candidates *candidates) {
  if (!subject || !candidates || !candidates->candidate) {
    return;
  }

  for (size_t i = 0; i < candidates->count; i++) {
    struct candidate *c = &candidates->candidate[i];
    if (!c->word) {
      c->is_anagram = UNCHECKED;
    } else {
      c->is_anagram = is_anagram(subject, c->word) ? IS_ANAGRAM : NOT_ANAGRAM;
    }
  }
}
