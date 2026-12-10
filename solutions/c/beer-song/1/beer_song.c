#include "beer_song.h"
#include <stdio.h>
#include <stdlib.h>

void recite(uint8_t start_bottles, uint8_t take_down, char **song) {
  for (uint8_t verse = 0; verse < take_down; verse++) {
    uint8_t bottles = start_bottles - verse;
    uint16_t line_index = verse * 3;
    if (bottles > 2) {
      sprintf(song[line_index],
              "%d bottles of beer on the wall, %d bottles of beer.", bottles,
              bottles);
      sprintf(
          song[line_index + 1],
          "Take one down and pass it around, %d bottles of beer on the wall.",
          bottles - 1);
    } else if (bottles == 2) {
      sprintf(song[line_index],
              "2 bottles of beer on the wall, 2 bottles of beer.");
      sprintf(
          song[line_index + 1],
          "Take one down and pass it around, 1 bottle of beer on the wall.");
    } else if (bottles == 1) {
      sprintf(song[line_index],
              "1 bottle of beer on the wall, 1 bottle of beer.");
      sprintf(song[line_index + 1],
              "Take it down and pass it around, no more bottles of beer on the "
              "wall.");
    } else {
      sprintf(song[line_index],
              "No more bottles of beer on the wall, no more bottles of beer.");
      sprintf(
          song[line_index + 1],
          "Go to the store and buy some more, 99 bottles of beer on the wall.");
    }
    if (verse != take_down - 1) {
      sprintf(song[line_index + 2], "");
    }
  }
}
