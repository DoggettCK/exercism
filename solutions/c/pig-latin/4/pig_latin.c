#include "pig_latin.h"

#include <stdlib.h>
#include <string.h>

// how many leading chars of word[0..len) move to the end
static size_t split_index(const char *word, size_t len) {
  if (strncmp(word, "xr", 2) == 0 || strncmp(word, "yt", 2) == 0) {
    return 0;
  }

  for (size_t i = 0; i < len; i++) {
    if (strchr("aeiou", word[i])) {
      return i;
    }
    if (word[i] == 'y' && i > 0) {
      return i;
    }
    if (word[i] == 'q' && i + 1 < len && word[i + 1] == 'u') {
      return i + 2;
    }
  }

  return len;
}

// writes translation of word[0..len) to out, returns new end of out
static char *translate_word(char *out, const char *word, size_t len) {
  size_t split = split_index(word, len);

  memcpy(out, word + split, len - split);
  out += len - split;
  memcpy(out, word, split);
  out += split;
  memcpy(out, "ay", 2);

  return out += 2;
}

char *translate(const char *phrase) {
  if (!phrase) {
    return NULL;
  }

  // at most (spaces + 1) words that each adds "ay"
  size_t max_words = 1;
  for (const char *p = phrase; *p; p++) {
    if (*p == ' ') {
      max_words++;
    }
  }

  char *result = calloc(strlen(phrase) + 2 * max_words + 1, sizeof(*result));

  if (!result) {
    return NULL;
  }

  char *out = result;
  const char *p = phrase;

  while (*p) {
    if (*p == ' ') {
      *out++ = *p++;
      continue;
    }

    size_t len = strcspn(p, " ");
    out = translate_word(out, p, len);
    p += len;
  }

  *out = '\0';

  return result;
}
