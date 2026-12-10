#include "beer_song.h"
#include <stdio.h>
#include <string.h>

void recite(uint8_t start_bottles, uint8_t take_down, char **song) {
  size_t line = 0;
  for (int verse = 0; verse < take_down; verse++) {
    int bottles = start_bottles - verse;
    if (verse > 0) {
      song[line++][0] = '\0';
    }
    switch (bottles) {
    case 0:
      strcpy(song[line++],
             "No more bottles of beer on the wall, no more bottles of beer.");
      strcpy(
          song[line++],
          "Go to the store and buy some more, 99 bottles of beer on the wall.");
      break;
    case 1:
      strcpy(song[line++], "1 bottle of beer on the wall, 1 bottle of beer.");
      strcpy(song[line++], "Take it down and pass it around, no more bottles "
                           "of beer on the wall.");
      break;
    case 2:
      strcpy(song[line++], "2 bottles of beer on the wall, 2 bottles of beer.");
      strcpy(song[line++],
             "Take one down and pass it around, 1 bottle of beer on the wall.");
      break;
    default:
      sprintf(song[line++],
              "%d bottles of beer on the wall, %d bottles of beer.", bottles,
              bottles);
      sprintf(
          song[line++],
          "Take one down and pass it around, %d bottles of beer on the wall.",
          bottles - 1);
      break;
    }
  }
}
