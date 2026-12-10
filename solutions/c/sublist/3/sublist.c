#include "sublist.h"
#include <stdbool.h>
#include <string.h>

static bool contains(const int *haystack, size_t haystack_len,
                     const int *needle, size_t needle_len) {
  if (needle_len == 0) {
    return true;
  }
  if (needle_len > haystack_len) {
    return false;
  }

  for (size_t i = 0; i <= haystack_len - needle_len; i++) {
    if (memcmp(haystack + i, needle, needle_len * sizeof(*needle)) == 0) {
      return true;
    }
  }
  return false;
}

comparison_result_t check_lists(int *list_to_compare, int *base_list,
                                size_t list_to_compare_element_count,
                                size_t base_list_element_count) {
  if (list_to_compare_element_count == base_list_element_count) {
    return contains(list_to_compare, list_to_compare_element_count, base_list,
                    base_list_element_count)
               ? EQUAL
               : UNEQUAL;
  }

  if (list_to_compare_element_count < base_list_element_count) {
    return contains(base_list, base_list_element_count, list_to_compare,
                    list_to_compare_element_count)
               ? SUBLIST
               : UNEQUAL;
  }

  return contains(list_to_compare, list_to_compare_element_count, base_list,
                  base_list_element_count)
             ? SUPERLIST
             : UNEQUAL;
}
