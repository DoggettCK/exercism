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

static int compute_value(const struct cell *c) {
  switch (c->type) {
  case CELL_COMPUTE1:
    return c->as.c1.fn(c->as.c1.input->value);
  case CELL_COMPUTE2:
    return c->as.c2.fn(c->as.c2.a->value, c->as.c2.b->value);
  default:
    break;
  }

  return c->value;
}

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

// allocate a cell from a template, compute its initial value, and register it
// with the reactor
static struct cell *new_cell(struct reactor *r, struct cell init) {
  struct cell *c = malloc(sizeof(*c));

  if (!c) {
    return NULL;
  }

  *c = init;
  c->reactor = r;
  c->value = compute_value(c);

  if (!add_cell(r, c)) {
    free(c);
    return NULL;
  }

  return c;
}

static void fire_callbacks(const struct cell *c) {
  if (c->value == c->prev_value) {
    return;
  }

  for (int i = 0; i < c->callback_count; ++i) {
    const struct callback_entry *cb = &c->callbacks[i];

    if (!cb->active) {
      continue;
    }

    cb->fn(cb->ctx, c->value);
  }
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
    free(r->cells[i]->callbacks);
    free(r->cells[i]);
  }

  free(r->cells);
  free(r);
}

struct cell *create_input_cell(struct reactor *r, int initial_value) {
  return new_cell(r, (struct cell){
                         .type = CELL_INPUT,
                         .value = initial_value,
                     });
}

struct cell *create_compute1_cell(struct reactor *r, struct cell *c,
                                  compute1 fn) {
  return new_cell(r, (struct cell){
                         .type = CELL_COMPUTE1,
                         .as.c1 =
                             {
                                 .input = c,
                                 .fn = fn,
                             },
                     });
}

struct cell *create_compute2_cell(struct reactor *r, struct cell *c1,
                                  struct cell *c2, compute2 fn) {
  return new_cell(r, (struct cell){
                         .type = CELL_COMPUTE2,
                         .as.c2 =
                             {
                                 .a = c1,
                                 .b = c2,
                                 .fn = fn,
                             },
                     });
}

int get_cell_value(struct cell *c) { return c->value; }
void set_cell_value(struct cell *c, int new_value) {
  if (c->type != CELL_INPUT || c->value == new_value) {
    return;
  }

  struct reactor *r = c->reactor;

  for (int i = 0; i < r->count; ++i) {
    r->cells[i]->prev_value = r->cells[i]->value;
  }

  c->value = new_value;

  // creation order is a valid topological order, so each cell's inputs are
  // already updated by the time we reach it.
  for (int i = 0; i < r->count; ++i) {
    r->cells[i]->value = compute_value(r->cells[i]);
  }

  for (int i = 0; i < r->count; ++i) {
    fire_callbacks(r->cells[i]);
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
    return;
  }

  c->callbacks[id].active = false;
}
