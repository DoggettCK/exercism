#include "list_ops.h"

list_t *new_list(size_t length, list_element_t elements[]) {
  list_t *list = malloc(sizeof(*list) + length * sizeof(list_element_t));

  if (!list) {
    return NULL;
  }

  list->length = length;

  if (!elements) {
    return list;
  }

  for (size_t i = 0; i < length; i++) {
    list->elements[i] = elements[i];
  }

  return list;
}

list_t *append_list(list_t *list1, list_t *list2) {
  if (!list1 && !list2) {
    return new_list(0, NULL);
  }

  if (!list1) {
    return new_list(list2->length, list2->elements);
  }

  if (!list2) {
    return new_list(list1->length, list1->elements);
  }

  list_t *list = new_list(list1->length + list2->length, list1->elements);

  if (!list) {
    return NULL;
  }

  for (size_t i = 0; i < list2->length; i++) {
    list->elements[list1->length + i] = list2->elements[i];
  }

  return list;
}

list_t *filter_list(list_t *list, bool (*filter)(list_element_t)) {
  if (!list) {
    return new_list(0, NULL);
  }

  list_t *filtered_list = new_list(list->length, NULL);

  if (!filtered_list) {
    return NULL;
  }

  size_t count = 0;

  for (size_t i = 0; i < list->length; i++) {
    if (filter(list->elements[i])) {
      filtered_list->elements[count++] = list->elements[i];
    }
  }

  if (count == list->length) {
    return filtered_list;
  }

  list_t *result = new_list(count, filtered_list->elements);

  delete_list(filtered_list);

  return result;
}

size_t length_list(list_t *list) {
  if (!list) {
    return 0;
  }

  return list->length;
}

list_t *map_list(list_t *list, list_element_t (*map)(list_element_t)) {
  if (!list) {
    return new_list(0, NULL);
  }

  list_t *mapped_list = new_list(list->length, NULL);

  if (!mapped_list) {
    return NULL;
  }

  for (size_t i = 0; i < list->length; i++) {
    mapped_list->elements[i] = map(list->elements[i]);
  }

  return mapped_list;
}

list_element_t foldl_list(list_t *list, list_element_t initial,
                          list_element_t (*foldl)(list_element_t,
                                                  list_element_t)) {
  if (!list) {
    return initial;
  }

  list_element_t result = initial;

  for (size_t i = 0; i < list->length; i++) {
    result = foldl(list->elements[i], result);
  }

  return result;
}

list_element_t foldr_list(list_t *list, list_element_t initial,
                          list_element_t (*foldr)(list_element_t,
                                                  list_element_t)) {
  if (!list) {
    return initial;
  }

  list_element_t result = initial;

  for (size_t i = list->length; i > 0; i--) {
    result = foldr(list->elements[i - 1], result);
  }

  return result;
}

list_t *reverse_list(list_t *list) {
  if (!list) {
    return new_list(0, NULL);
  }

  list_t *reversed_list = new_list(list->length, NULL);

  if (!reversed_list) {
    return NULL;
  }

  for (size_t i = 0; i < list->length; i++) {
    list_element_t temp = list->elements[i];
    reversed_list->elements[i] = list->elements[list->length - 1 - i];
    reversed_list->elements[list->length - 1 - i] = temp;
  }

  return reversed_list;
}

void delete_list(list_t *list) {
  if (list) {
    free(list);
  }
}
