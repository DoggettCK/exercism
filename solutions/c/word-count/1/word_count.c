#include "word_count.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALPHABET                                                               \
  "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ01234567890'"

static bool seen_word(const char *word, word_count_word_t *words,
                      int uniqueWords) {
  for (int i = 0; i < uniqueWords; i++) {
    if (strcmp(word, words[i].text) == 0) {
      return true;
    }
  }
  return false;
}

static void increment_word_seen(const char *word, word_count_word_t *words,
                                int uniqueWords) {
  for (int i = 0; i < uniqueWords; i++) {
    if (strcmp(word, words[i].text) == 0) {
      words[i].count++;
      return;
    }
  }
}

// count_words - routine to classify the unique words and their frequency in a
// sentence inputs:
//    sentence =  a null-terminated string containing that is analyzed
//
// outputs:
//    words = allocated structure to record the words found and their
//    frequency uniqueWords - number of words in the words structure
//           returns a negative number if an error.
//           words will contain the results up to that point.
int count_words(const char *sentence, word_count_word_t *words) {
  if (!sentence || !words) {
    return -1;
  }

  char *word_buffer = calloc(1, MAX_WORD_LENGTH + 1);

  // TODO: Free at end
  if (!word_buffer) {
    return -1;
  }

  int count = 0;

  const char *c = sentence;

  while (*c) {
    size_t word_len = strspn(c, ALPHABET);

    if (word_len <= 0) {
      c++;
      continue;
    }

    if (word_len > MAX_WORD_LENGTH) {
      free(word_buffer);
      return -1;
    }

    memcpy(word_buffer, c, word_len);
    word_buffer[word_len] = '\0';

    size_t stripped_len = word_len;

    // strip leading and trailing apostrophes if they exist
    if (stripped_len > 0 && word_buffer[0] == '\'') {
      memmove(word_buffer, word_buffer + 1, stripped_len - 1);
      word_buffer[stripped_len - 1] = '\0';
      stripped_len--;
    }
    if (stripped_len > 0 && word_buffer[stripped_len - 1] == '\'') {
      word_buffer[stripped_len - 1] = '\0';
      stripped_len--;
    }

    if (strlen(word_buffer) == 0) {
      c += word_len;
      continue;
    }

    for (char *p = word_buffer; *p; p++) {
      *p = tolower(*p);
    }

    if (seen_word(word_buffer, words, count)) {
      increment_word_seen(word_buffer, words, count);
    } else {
      strncpy(words[count].text, word_buffer, MAX_WORD_LENGTH);
      words[count].count = 1;
      count++;
    }

    c += word_len;
  }

  // for (int i = 0; i < count; i++) {
  //   printf("Word: '%s', Length: %lu, Count: %d\n", words[i].text,
  //          strlen(words[i].text), words[i].count);
  // }

  return count;
}
