#include "react.h"

#include <stdbool.h>
#include <stdlib.h>

enum cell_type {
  CELL_INPUT,
  CELL_COMPUTE1,
  CELL_COMPUTE2,
};

struct callback_entry {
  callback fn;
  void *ctx;
  bool active;
};

struct cell {
  enum cell_type type;
  int value;
  int prev_value;
  struct reactor *reactor;

  union {
    struct {
      struct cell *input;
      compute1 fn;
    } c1;
    struct {
      struct cell *a;
      struct cell *b;
      compute2 fn;
    } c2;
  } as;

  struct callback_entry *callbacks;
  int callback_count;
  int callback_capacity;
};

struct reactor {
  struct cell **cells;
  int count;
  int capacity;
};

static bool add_cell(struct reactor *r, struct cell *c) {
  if (r->count >= r->capacity) {
    int new_capacity = r->capacity == 0 ? 4 : r->capacity * 2;

    struct cell **new_cells =
        realloc(r->cells, new_capacity * sizeof(*new_cells));

    if (!new_cells) {
      return false;
    }

    r->cells = new_cells;
    r->capacity = new_capacity;
  }

  r->cells[r->count++] = c;

  return true;
}

struct reactor *create_reactor(void) {
  return calloc(1, sizeof(struct reactor));
}

// destroy_reactor should free all cells created under that reactor.
void destroy_reactor(struct reactor *r) {
  if (!r) {
    return;
  }

  for (int i = 0; i < r->count; ++i) {
    if (!r->cells[i]) {
      continue;
    }
    free(r->cells[i]->callbacks);
    free(r->cells[i]);
  }

  free(r->cells);
  free(r);
}

struct cell *create_input_cell(struct reactor *r, int initial_value) {
  struct cell *c = malloc(sizeof(*c));

  if (!c) {
    return NULL;
  }

  *c = (struct cell){
      .type = CELL_INPUT,
      .value = initial_value,
      .reactor = r,
  };

  if (!add_cell(r, c)) {
    free(c);
    return NULL;
  }

  return c;
}

struct cell *create_compute1_cell(struct reactor *r, struct cell *c,
                                  compute1 fn) {
  struct cell *new_cell = malloc(sizeof(*new_cell));

  if (!new_cell) {
    return NULL;
  }

  *new_cell = (struct cell){
      .type = CELL_COMPUTE1,
      .value = fn(c->value),
      .reactor = r,
      .as.c1.input = c,
      .as.c1.fn = fn,
  };

  if (!add_cell(r, new_cell)) {
    free(new_cell);
    return NULL;
  }

  return new_cell;
}

struct cell *create_compute2_cell(struct reactor *r, struct cell *c1,
                                  struct cell *c2, compute2 fn) {
  struct cell *new_cell = malloc(sizeof(*new_cell));

  if (!new_cell) {
    return NULL;
  }

  *new_cell = (struct cell){
      .type = CELL_COMPUTE2,
      .value = fn(c1->value, c2->value),
      .reactor = r,
      .as.c2.a = c1,
      .as.c2.b = c2,
      .as.c2.fn = fn,
  };

  if (!add_cell(r, new_cell)) {
    free(new_cell);
    return NULL;
  }

  return new_cell;
}

int get_cell_value(struct cell *c) { return c->value; }
void set_cell_value(struct cell *c, int new_value) {
  if (c->type != CELL_INPUT) {
    return; // can't set on computed cell
  }

  if (c->value == new_value) {
    return; // no change, no need to propagate
  }

  c->prev_value = c->value;
  c->value = new_value;

  // set previous values
  for (int i = 0; i < c->reactor->count; ++i) {
    struct cell *dependent = c->reactor->cells[i];

    dependent->prev_value = dependent->value;
  }

  // compute dependent cells
  for (int i = 0; i < c->reactor->count; ++i) {
    struct cell *dependent = c->reactor->cells[i];

    switch (dependent->type) {
    case CELL_COMPUTE1: {
      dependent->value = dependent->as.c1.fn(dependent->as.c1.input->value);
      break;
    }
    case CELL_COMPUTE2: {
      dependent->value = dependent->as.c2.fn(dependent->as.c2.a->value,
                                             dependent->as.c2.b->value);
      break;
    }
    default:
      break;
    }
  }

  // call callbacks for any changed cells
  for (int i = 0; i < c->reactor->count; ++i) {
    struct cell *dependent = c->reactor->cells[i];

    if (dependent->value == dependent->prev_value) {
      continue;
    }

    for (int j = 0; j < dependent->callback_count; ++j) {
      if (!dependent->callbacks[j].active) {
        continue;
      }

      dependent->callbacks[j].fn(dependent->callbacks[j].ctx, dependent->value);
    }
  }
}

// The callback should be called with the same void * given in add_callback.
callback_id add_callback(struct cell *c, void *ctx, callback cb) {
  if (c->callback_count >= c->callback_capacity) {
    int new_capacity = c->callback_capacity == 0 ? 4 : c->callback_capacity * 2;

    struct callback_entry *new_callbacks =
        realloc(c->callbacks, new_capacity * sizeof(*new_callbacks));

    if (!new_callbacks) {
      return -1;
    }

    c->callbacks = new_callbacks;
    c->callback_capacity = new_capacity;
  }

  callback_id id = c->callback_count++;

  c->callbacks[id] = (struct callback_entry){
      .fn = cb,
      .ctx = ctx,
      .active = true,
  };

  return id;
}

void remove_callback(struct cell *c, callback_id id) {
  if (id < 0 || id >= c->callback_count) {
    return; // Invalid callback_id
  }

  c->callbacks[id].active = false;
}
