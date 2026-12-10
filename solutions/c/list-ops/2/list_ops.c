#include "list_ops.h"
#include <string.h>

static void copy_into(list_element_t *dest, const list_t *src) {
  if (src) {
    memcpy(dest, src->elements, src->length * sizeof(*dest));
  }
}

list_t *new_list(size_t length, list_element_t elements[]) {
  list_t *list = malloc(sizeof(*list) + length * sizeof(*list->elements));

  if (!list) {
    return NULL;
  }

  list->length = length;

  if (elements) {
    memcpy(list->elements, elements, length * sizeof(*list->elements));
  }

  return list;
}

list_t *append_list(list_t *list1, list_t *list2) {
  size_t length_1 = length_list(list1);

  list_t *list = new_list(length_1 + length_list(list2), NULL);

  if (!list) {
    return NULL;
  }

  copy_into(list->elements, list1);
  copy_into(list->elements + length_1, list2);

  return list;
}

list_t *filter_list(list_t *list, bool (*filter)(list_element_t)) {
  size_t length = length_list(list);
  list_t *filtered = new_list(length, NULL);

  if (!filtered) {
    return NULL;
  }

  size_t count = 0;

  for (size_t i = 0; i < length; i++) {
    if (filter(list->elements[i])) {
      filtered->elements[count++] = list->elements[i];
    }
  }
  filtered->length = count;

  // If shrinking fails, the oversized allocation is harmless, so we can ignore
  // the return value.
  list_t *shrunk = realloc(filtered, sizeof(*filtered) +
                                         count * sizeof(*filtered->elements));

  return shrunk ? shrunk : filtered;
}

size_t length_list(list_t *list) { return list ? list->length : 0; }

list_t *map_list(list_t *list, list_element_t (*map)(list_element_t)) {
  size_t length = length_list(list);

  list_t *mapped = new_list(length, NULL);

  if (!mapped) {
    return NULL;
  }

  for (size_t i = 0; i < length; i++) {
    mapped->elements[i] = map(list->elements[i]);
  }

  return mapped;
}

list_element_t foldl_list(list_t *list, list_element_t initial,
                          list_element_t (*foldl)(list_element_t,
                                                  list_element_t)) {
  list_element_t acc = initial;

  for (size_t i = 0; i < length_list(list); i++) {
    acc = foldl(list->elements[i], acc);
  }

  return acc;
}

list_element_t foldr_list(list_t *list, list_element_t initial,
                          list_element_t (*foldr)(list_element_t,
                                                  list_element_t)) {
  list_element_t acc = initial;

  for (size_t i = length_list(list); i > 0; i--) {
    acc = foldr(list->elements[i - 1], acc);
  }

  return acc;
}

list_t *reverse_list(list_t *list) {
  size_t length = length_list(list);

  list_t *reversed = new_list(length, NULL);

  if (!reversed) {
    return NULL;
  }

  for (size_t i = 0; i < list->length; i++) {
    reversed->elements[i] = list->elements[list->length - 1 - i];
  }

  return reversed;
}

void delete_list(list_t *list) { free(list); }
