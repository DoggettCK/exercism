#include "pig_latin.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *duplicate(const char *word) {
  size_t len = strlen(word) + 1;
  char *dup = malloc(len);

  if (dup) {
    memcpy(dup, word, len);
  }

  return dup;
}

static char *translate_word(const char *word) {
  int len = strlen(word) + 4;
  char *translated = calloc(len, 1);

  if (!translated) {
    return NULL;
  }

  int split_index = 0;

  for (int i = 0; word[i] != '\0'; i++) {
    if (strchr("aeiou", word[i]) != NULL) {
      split_index = i;
      break;
    }
    if (((strncmp(word + i, "yt", 2) == 0) ||
         strncmp(word + i, "xr", 2) == 0) &&
        i == 0) {
      split_index = 0;
      break;
    }
    if (strncmp(word + i, "qu", 2) == 0) {
      split_index = i + 2;
      break;
    }
    if (word[i] == 'y' && i >= 1) {
      split_index = i;
      break;
    }
  }

  if (split_index == 0) {
    strcat(translated, word);
    strcat(translated, "ay");
  } else {
    strcat(translated, word + split_index);
    strncat(translated, word, split_index);
    strcat(translated, "ay");
  }

  return translated;
}

static char **split_and_translate(const char *phrase) {
  int word_count = 1;

  for (const char *p = phrase; *p != '\0'; p++) {
    if (*p == ' ') {
      word_count++;
    }
  }

  char **words = calloc(word_count + 1, sizeof(*words));
  if (!words) {
    return NULL;
  }

  char *dup = duplicate(phrase);

  if (!dup) {
    free(words);
    return NULL;
  }

  char *word = strtok(dup, " ");
  int i = 0;

  while (word != NULL) {
    char *translated_word = translate_word(word);

    if (!translated_word) {
      free(dup);
      for (int j = 0; j < i; j++) {
        free(words[j]);
      }
      free(words);

      return NULL;
    }

    words[i++] = translated_word;
    word = strtok(NULL, " ");
  }

  words[i] = NULL;

  free(dup);

  return words;
}

static char *join_words(char **words) {
  if (!words) {
    return NULL;
  }

  size_t total_length = 0;

  for (int i = 0; words[i] != NULL; i++) {
    total_length += strlen(words[i]) + 1;
  }

  char *result = malloc(total_length);

  if (!result) {
    for (int i = 0; words[i] != NULL; i++) {
      free(words[i]);
    }
    free(words);
    return NULL;
  }

  result[0] = '\0';

  for (int i = 0; words[i] != NULL; i++) {
    strcat(result, words[i]);

    if (words[i + 1] != NULL) {
      strcat(result, " ");
    }

    free(words[i]);
  }

  free(words);

  return result;
}

char *translate(const char *phrase) {
  if (!phrase) {
    return NULL;
  }

  if (strlen(phrase) == 0) {
    char *empty_string = malloc(1);
    if (empty_string) {
      empty_string[0] = '\0';
    }
    return empty_string;
  }

  return join_words(split_and_translate(phrase));
}
