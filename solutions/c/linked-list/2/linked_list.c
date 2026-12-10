#include "linked_list.h"
#include <stddef.h>
#include <stdlib.h>

struct list_node {
  struct list_node *prev, *next;
  ll_data_t data;
};

struct list {
  size_t count;
  struct list_node *first, *last;
};

static struct list_node *node_create(ll_data_t data) {
  struct list_node *node = calloc(1, sizeof(*node));

  if (node) {
    node->data = data;
  }

  return node;
}

// detach node from list, free it, return its data
// preconditions: list is not NULL, node is not NULL
static ll_data_t node_remove(struct list *list, struct list_node *node) {
  if (node->prev) {
    node->prev->next = node->next;
  } else {
    list->first = node->next;
  }

  if (node->next) {
    node->next->prev = node->prev;
  } else {
    list->last = node->prev;
  }

  ll_data_t data = node->data;
  free(node);
  list->count--;
  return data;
}

// constructs a new (empty) list
struct list *list_create(void) { return calloc(1, sizeof(struct list)); }

// counts the items on a list
size_t list_count(const struct list *list) { return list ? list->count : 0; }

// inserts item at back of a list
void list_push(struct list *list, ll_data_t item_data) {
  if (!list) {
    return;
  }

  struct list_node *node = node_create(item_data);

  if (!node) {
    return;
  }

  node->prev = list->last;
  if (list->last) {
    list->last->next = node;
  } else {
    list->first = node;
  }

  list->last = node;
  list->count++;
}

// removes item from back of a list
ll_data_t list_pop(struct list *list) {
  if (!list || !list->last) {
    return 0;
  }

  return node_remove(list, list->last);
}

// inserts item at front of a list
void list_unshift(struct list *list, ll_data_t item_data) {
  if (!list) {
    return;
  }

  struct list_node *node = node_create(item_data);

  if (!node) {
    return;
  }

  node->next = list->first;

  if (list->first) {
    list->first->prev = node;
  } else {
    list->last = node;
  }

  list->first = node;
  list->count++;
}

// removes item from front of a list
ll_data_t list_shift(struct list *list) {
  if (!list || !list->first) {
    return 0;
  }

  return node_remove(list, list->first);
}

// deletes a node that holds the matching data
void list_delete(struct list *list, ll_data_t data) {
  if (!list) {
    return;
  }

  for (struct list_node *node = list->first; node; node = node->next) {
    if (node->data == data) {
      node_remove(list, node);
      return;
    }
  }
}

// destroys an entire list
// list will be a dangling pointer after calling this method on it
void list_destroy(struct list *list) {
  if (!list) {
    return;
  }

  struct list_node *node = list->first;

  while (node) {
    struct list_node *next = node->next;
    free(node);
    node = next;
  }

  free(list);
}
