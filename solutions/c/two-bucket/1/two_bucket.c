#include "two_bucket.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  bucket_liters_t b1;
  bucket_liters_t b2;
  int moves;
} state_t;

static bucket_liters_t min(bucket_liters_t a, bucket_liters_t b) {
  return (a < b) ? a : b;
}

static void enqueue(state_t *queue, size_t *tail, state_t state) {
  queue[*tail] = state;
  (*tail)++;
}

static state_t dequeue(state_t *queue, size_t *head) {
  state_t state = queue[*head];
  (*head)++;
  return state;
}

bucket_result_t measure(bucket_liters_t bucket_1_size,
                        bucket_liters_t bucket_2_size,
                        bucket_liters_t goal_volume, bucket_id_t start_bucket) {
  bucket_liters_t start_capacity =
      (start_bucket == BUCKET_ID_1) ? bucket_1_size : bucket_2_size;
  bucket_liters_t other_capacity =
      (start_bucket == BUCKET_ID_1) ? bucket_2_size : bucket_1_size;
  bool visited[start_capacity + 1][other_capacity + 1];
  memset(visited, 0, sizeof(visited));

  size_t max_states = (start_capacity + 1) * (other_capacity + 1);
  state_t queue[max_states];
  memset(queue, 0, sizeof(queue));

  size_t head = 0, tail = 0;

  state_t first = {
      .b1 = start_capacity,
      .b2 = 0,
      .moves = 1,
  };

  enqueue(queue, &tail, first);
  visited[first.b1][first.b2] = true;

  while (head < tail) {
    state_t current = dequeue(queue, &head);

    if (current.b1 == goal_volume) {
      return (bucket_result_t){
          .possible = true,
          .move_count = current.moves,
          .goal_bucket =
              start_bucket == BUCKET_ID_1 ? BUCKET_ID_1 : BUCKET_ID_2,
          .other_bucket_liters = current.b2,
      };
    }
    if (current.b2 == goal_volume) {
      return (bucket_result_t){
          .possible = true,
          .move_count = current.moves,
          .goal_bucket =
              start_bucket == BUCKET_ID_1 ? BUCKET_ID_2 : BUCKET_ID_1,
          .other_bucket_liters = current.b1,
      };
    }

    bucket_liters_t start = current.b1;
    bucket_liters_t other = current.b2;
    bucket_liters_t to_other = min(other_capacity - other, start);
    bucket_liters_t to_start = min(start_capacity - start, other);
    int next_move = current.moves + 1;

    state_t next_states[6] = {
        {.b1 = start_capacity, .b2 = other, .moves = next_move}, // Fill start
        {.b1 = start, .b2 = other_capacity, .moves = next_move}, // Fill other
        {.b1 = 0, .b2 = other, .moves = next_move},              // Empty start
        {.b1 = start, .b2 = 0, .moves = next_move},              // Empty other
        {.b1 = start - to_other,
         .b2 = other + to_other,
         .moves = next_move}, // Pour from start to other
        {.b1 = start + to_start,
         .b2 = other - to_start,
         .moves = next_move}, // Pour from other to start
    };

    for (int i = 0; i < 6; i++) {
      if (visited[next_states[i].b1][next_states[i].b2]) {
        continue;
      }
      if (next_states[i].b1 == 0 && next_states[i].b2 == other_capacity) {
        continue;
      }
      enqueue(queue, &tail, next_states[i]);
      visited[next_states[i].b1][next_states[i].b2] = true;
    }
  }

  return (bucket_result_t){
      .possible = false,
      .move_count = 0,
      .goal_bucket = start_bucket,
      .other_bucket_liters = 0,
  };
}
