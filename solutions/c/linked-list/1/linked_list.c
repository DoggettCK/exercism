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

// constructs a new (empty) list
struct list *list_create(void) {
  struct list *list = calloc(1, sizeof(struct list));

  if (list) {
    list->first = NULL;
    list->last = NULL;
  }

  return list;
}

// counts the items on a list
size_t list_count(const struct list *list) { return list ? list->count : 0; }

// inserts item at back of a list
void list_push(struct list *list, ll_data_t item_data) {
  if (!list) {
    return;
  }

  struct list_node *node = calloc(1, sizeof(struct list_node));

  if (!node) {
    return;
  }

  node->data = item_data;

  if (list->last) {
    list->last->next = node;
    node->prev = list->last;
    list->last = node;
  } else {
    list->first = node;
    list->last = node;
  }

  list->count++;
}

// removes item from back of a list
ll_data_t list_pop(struct list *list) {
  if (!list || !list->last) {
    return 0;
  }

  struct list_node *node = list->last;
  ll_data_t data = node->data;

  if (node->prev) {
    node->prev->next = NULL;
    list->last = node->prev;
  } else {
    list->first = NULL;
    list->last = NULL;
  }

  free(node);
  list->count--;

  return data;
}

// inserts item at front of a list
void list_unshift(struct list *list, ll_data_t item_data) {
  if (!list) {
    return;
  }

  struct list_node *node = calloc(1, sizeof(struct list_node));

  if (!node) {
    return;
  }

  node->data = item_data;

  if (list->first) {
    list->first->prev = node;
    node->next = list->first;
    list->first = node;
  } else {
    list->first = node;
    list->last = node;
  }

  list->count++;
}

// removes item from front of a list
ll_data_t list_shift(struct list *list) {
  if (!list || !list->first) {
    return 0;
  }

  struct list_node *node = list->first;
  ll_data_t data = node->data;

  if (node->next) {
    node->next->prev = NULL;
    list->first = node->next;
  } else {
    list->first = NULL;
    list->last = NULL;
  }

  free(node);
  list->count--;

  return data;
}

// deletes a node that holds the matching data
void list_delete(struct list *list, ll_data_t data) {
  if (!list) {
    return;
  }

  struct list_node *node = list->first;
  while (node) {
    if (node->data == data) {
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

      free(node);
      list->count--;
      return;
    }

    node = node->next;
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
