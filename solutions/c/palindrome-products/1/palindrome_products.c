#include "palindrome_products.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static bool is_palindrome(int n) {
  int reversed = 0, original = n;

  while (n > 0) {
    reversed = reversed * 10 + n % 10;
    n /= 10;
  }

  return original == reversed;
}

product_t *get_palindrome_product(int from, int to) {
  product_t *p = malloc(sizeof(*p));

  if (!p) {
    return NULL;
  }

  p->smallest = -1;
  p->largest = -1;
  p->factors_sm = NULL;
  p->factors_lg = NULL;
  p->error[0] = '\0';

  if (from > to) {
    snprintf(p->error, MAXERR - 1, "invalid input: min is %d and max is %d",
             from, to);
    return p;
  }

  for (int i = from; i <= to; i++) {
    for (int j = i; j <= to; j++) {
      int product = i * j;
      if (is_palindrome(product)) {
        if (p->smallest == -1 || product < p->smallest) {
          p->smallest = product;

          free(p->factors_sm);

          factor_t *new_factor = malloc(sizeof(factor_t));

          if (!new_factor) {
            free_product(p);
            return NULL;
          }

          new_factor->factor_a = i;
          new_factor->factor_b = j;
          new_factor->next = NULL;

          p->factors_sm = new_factor;
        } else if (product == p->smallest) {
          factor_t *new_factor = malloc(sizeof(factor_t));

          if (!new_factor) {
            free_product(p);
            return NULL;
          }

          new_factor->factor_a = i;
          new_factor->factor_b = j;
          new_factor->next = p->factors_sm;

          p->factors_sm = new_factor;
        }

        if (product > p->largest) {
          p->largest = product;

          free(p->factors_lg);

          factor_t *new_factor = malloc(sizeof(factor_t));

          if (!new_factor) {
            free_product(p);
            return NULL;
          }

          new_factor->factor_a = i;
          new_factor->factor_b = j;
          new_factor->next = NULL;

          p->factors_lg = new_factor;
        } else if (product == p->largest) {
          factor_t *new_factor = malloc(sizeof(factor_t));

          if (!new_factor) {
            free_product(p);
            return NULL;
          }

          new_factor->factor_a = i;
          new_factor->factor_b = j;
          new_factor->next = p->factors_lg;

          p->factors_lg = new_factor;
        }
      }
    }
  }

  if (p->smallest == -1) {
    snprintf(p->error, MAXERR - 1,
             "no palindrome with factors in the range %d to %d", from, to);
  }

  return p;
}

void free_product(product_t *p) {
  if (p) {
    free(p->factors_sm);
    free(p->factors_lg);
    free(p);
  }
}
