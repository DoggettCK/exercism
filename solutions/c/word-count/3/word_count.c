#include "word_count.h"
#include <ctype.h>
#include <string.h>

static const char WORD_CHARS[] = "abcdefghijklmnopqrstuvwxyz"
                                 "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                                 "0123456789'";

static int find_word(const word_count_word_t *words, int count,
                     const char *word) {
  for (int i = 0; i < count; i++) {
    if (strcmp(words[i].text, word) == 0) {
      return i;
    }
  }
  return -1;
}

int count_words(const char *sentence, word_count_word_t *words) {
  if (!sentence || !words) {
    return -1;
  }

  int count = 0;
  const char *p = sentence;

  while (*p) {
    p += strcspn(p, WORD_CHARS);
    const char *start = p;
    size_t len = strspn(p, WORD_CHARS);

    p += len;

    // strip surrounding quotes but keep inner apostrophes (e.g. won't)
    if (len > 0 && start[0] == '\'') {
      start++;
      len--;
    }
    if (len > 0 && start[len - 1] == '\'') {
      len--;
    }
    if (len == 0) {
      continue;
    }
    if (len > MAX_WORD_LENGTH) {
      return EXCESSIVE_LENGTH_WORD;
    }

    char word[MAX_WORD_LENGTH + 1];
    for (size_t i = 0; i < len; i++) {
      word[i] = (char)tolower((unsigned char)start[i]);
    }
    word[len] = '\0';

    int index = find_word(words, count, word);
    if (index >= 0) {
      words[index].count++;
    } else if (count == MAX_WORDS) {
      return EXCESSIVE_NUMBER_OF_WORDS;
    } else {
      strcpy(words[count].text, word);
      words[count].count = 1;
      count++;
    }
  }

  return count;
}
