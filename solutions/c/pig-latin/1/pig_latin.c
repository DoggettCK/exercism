#include "pig_latin.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *translate_word(const char *word) {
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

char **split_and_translate(const char *phrase) {
  char **words = malloc(sizeof(char *) * 10);
  char *word = strtok(strdup(phrase), " ");
  int i = 0;

  while (word != NULL) {
    words[i++] = translate_word(strdup(word));
    word = strtok(NULL, " ");
  }

  words[i] = NULL;
  return words;
}

char *join_words(char **words) {
  size_t total_length = 0;
  for (int i = 0; words[i] != NULL; i++) {
    total_length += strlen(words[i]) + 1;
  }

  char *result = malloc(total_length);

  if (!result) {
    return NULL;
  }

  result[0] = '\0';

  for (int i = 0; words[i] != NULL; i++) {
    strcat(result, words[i]);
    if (words[i + 1] != NULL) {
      strcat(result, " ");
    }
  }

  return result;
}

char *translate(const char *phrase) {
  return join_words(split_and_translate(phrase));
}
