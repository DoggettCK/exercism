#include "sublist.h"

comparison_result_t check_lists(int *list_to_compare, int *base_list,
                                size_t list_to_compare_element_count,
                                size_t base_list_element_count) {
  if (list_to_compare_element_count == 0) {
    return base_list_element_count == 0 ? EQUAL : SUBLIST;
  }
  if (base_list_element_count == 0) {
    return SUPERLIST;
  }

  if (list_to_compare_element_count == base_list_element_count) {
    for (size_t i = 0; i < list_to_compare_element_count; i++) {
      if (list_to_compare[i] != base_list[i]) {
        return UNEQUAL;
      }
    }
    return EQUAL;
  }

  if (list_to_compare_element_count < base_list_element_count) {
    for (size_t i = 0;
         i <= base_list_element_count - list_to_compare_element_count; i++) {
      size_t j;
      for (j = 0; j < list_to_compare_element_count; j++) {
        if (list_to_compare[j] != base_list[i + j]) {
          break;
        }
      }
      if (j == list_to_compare_element_count) {
        return SUBLIST;
      }
    }
  } else {
    for (size_t i = 0;
         i <= list_to_compare_element_count - base_list_element_count; i++) {
      size_t j;
      for (j = 0; j < base_list_element_count; j++) {
        if (base_list[j] != list_to_compare[i + j]) {
          break;
        }
      }
      if (j == base_list_element_count) {
        return SUPERLIST;
      }
    }
  }

  return UNEQUAL;
}
