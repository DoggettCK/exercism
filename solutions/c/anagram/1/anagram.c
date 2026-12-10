#include "anagram.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define ALPHABET_SIZE 26

static bool is_anagram(const char *subject, const char *candidate) {
  if (!subject || !candidate) {
    return false;
  }

  size_t subject_len = strlen(subject);
  size_t candidate_len = strlen(candidate);

  if (subject_len != candidate_len) {
    return false;
  }

  int char_counts[ALPHABET_SIZE] = {0};
  bool all_match = true;

  for (size_t i = 0; i < subject_len; i++) {
    unsigned char subject_char = (unsigned char)tolower(subject[i]);
    unsigned char candidate_char = (unsigned char)tolower(candidate[i]);

    if (subject_char >= 'a' && subject_char <= 'z') {
      char_counts[subject_char - 'a']++;
    }

    if (candidate_char >= 'a' && candidate_char <= 'z') {
      char_counts[candidate_char - 'a']--;
    }

    all_match &= (subject_char == candidate_char);
  }

  if (all_match) {
    return false;
  }

  for (int i = 0; i < ALPHABET_SIZE; i++) {
    if (char_counts[i] != 0) {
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
      continue;
    }

    c->is_anagram = is_anagram(subject, c->word) ? IS_ANAGRAM : NOT_ANAGRAM;
  }
}
