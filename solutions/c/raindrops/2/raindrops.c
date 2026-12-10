#include "raindrops.h"
#include <stdio.h>
#include <string.h>

typedef struct {
  int divisor;
  const char *sound;
  size_t sound_length;
} raindrop_sound_t;

// RULE only works if passed a string literal. If you pass a pointer to a
// string, sizeof will return the size of the pointer, not the length of the
// string.
#define RULE(d, s) {d, s, sizeof(s) - 1}

static const raindrop_sound_t RAINDROP_SOUNDS[] = {
    RULE(3, "Pling"),
    RULE(5, "Plang"),
    RULE(7, "Plong"),
};

void convert(char result[], int drops) {
  int pos = 0;
  result[0] = '\0';
  size_t count = sizeof(RAINDROP_SOUNDS) / sizeof(RAINDROP_SOUNDS[0]);

  for (size_t i = 0; i < count; ++i) {
    if (drops % RAINDROP_SOUNDS[i].divisor == 0) {
      memcpy(result + pos, RAINDROP_SOUNDS[i].sound,
             RAINDROP_SOUNDS[i].sound_length);
      pos += RAINDROP_SOUNDS[i].sound_length;
    }
  }
  result[pos] = '\0';

  if (result[0] == '\0')
    sprintf(result, "%d", drops);
}
