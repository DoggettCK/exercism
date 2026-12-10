#include "two_bucket.h"

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

typedef struct {
  bucket_liters_t start;
  bucket_liters_t other;
  int moves;
} state_t;

static bucket_liters_t min(bucket_liters_t a, bucket_liters_t b) {
  return (a < b) ? a : b;
}

static bucket_result_t success(int moves, bucket_id_t goal_bucket,
                               bucket_liters_t other_bucket_liters) {
  return (bucket_result_t){
      .possible = true,
      .move_count = moves,
      .goal_bucket = goal_bucket,
      .other_bucket_liters = other_bucket_liters,
  };
}

bucket_result_t measure(bucket_liters_t bucket_1_size,
                        bucket_liters_t bucket_2_size,
                        bucket_liters_t goal_volume, bucket_id_t start_bucket) {
  const bool starts_with_1 = start_bucket == BUCKET_ID_1;
  const bucket_id_t other_bucket = starts_with_1 ? BUCKET_ID_2 : BUCKET_ID_1;
  const bucket_liters_t start_capacity =
      starts_with_1 ? bucket_1_size : bucket_2_size;
  const bucket_liters_t other_capacity =
      starts_with_1 ? bucket_2_size : bucket_1_size;

  bool visited[start_capacity + 1][other_capacity + 1];
  memset(visited, 0, sizeof(visited));

  state_t queue[(size_t)(start_capacity + 1) * (other_capacity + 1)];
  size_t head = 0, tail = 0;

  // Rule: never end with the start bucket empty and the other bucket full.
  visited[0][other_capacity] = true;

  visited[start_capacity][0] = true;
  queue[tail++] = (state_t){.start = start_capacity, .other = 0, .moves = 1};

  while (head < tail) {
    const state_t s = queue[head++];

    if (s.start == goal_volume) {
      return success(s.moves, start_bucket, s.other);
    }
    if (s.other == goal_volume) {
      return success(s.moves, other_bucket, s.start);
    }

    const bucket_liters_t to_other = min(other_capacity - s.other, s.start);
    const bucket_liters_t to_start = min(start_capacity - s.start, s.other);
    const int moves = s.moves + 1;

    const state_t next[] = {
        {.start = 0, .other = s.other, .moves = moves}, // empty start
        {.start = s.start, .other = 0, .moves = moves}, // empty other
        {.start = start_capacity,
         .other = s.other,
         .moves = moves}, // fill start
        {.start = s.start,
         .other = other_capacity,
         .moves = moves}, // fill other
        {.start = s.start - to_other,
         .other = s.other + to_other,
         .moves = moves}, // pour start to other
        {.start = s.start + to_start,
         .other = s.other - to_start,
         .moves = moves}, // pour other to start
    };

    for (size_t i = 0; i < sizeof(next) / sizeof(next[0]); ++i) {
      const state_t n = next[i];
      if (visited[n.start][n.other]) {
        continue;
      }
      visited[n.start][n.other] = true;
      queue[tail++] = n;
    }
  }

  return (bucket_result_t){.possible = false};
}
