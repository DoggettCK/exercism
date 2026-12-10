#include "palindrome_products.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static bool is_palindrome(int n) {
  int reversed = 0;

  for (int remaining = n; remaining > 0; remaining /= 10) {
    reversed = reversed * 10 + remaining % 10;
  }

  return n == reversed;
}

static void free_factors(factor_t *f) {
  while (f) {
    factor_t *next = f->next;
    free(f);
    f = next;
  }
}

static bool push_factor(factor_t **head, int a, int b) {
  factor_t *f = malloc(sizeof(*f));
  if (!f) {
    return false;
  }

  *f = (factor_t){.factor_a = a, .factor_b = b, .next = *head};
  *head = f;

  return true;
}

product_t *get_palindrome_product(int from, int to) {
  product_t *p = malloc(sizeof(*p));

  if (!p) {
    return NULL;
  }

  *p = (product_t){.smallest = -1, .largest = -1};

  if (from > to) {
    snprintf(p->error, sizeof(p->error),
             "invalid input: min is %d and max is %d", from, to);
    return p;
  }

  for (int i = from; i <= to; i++) {
    for (int j = i; j <= to; j++) {
      int product = i * j;
      if (!is_palindrome(product)) {
        continue;
      }

      if (p->smallest == -1 || product < p->smallest) {
        free_factors(p->factors_sm);

        p->factors_sm = NULL;
        p->smallest = product;
      }

      if (product == p->smallest && !push_factor(&p->factors_sm, i, j)) {
        goto fail;
      }

      if (product > p->largest) {
        free_factors(p->factors_lg);

        p->factors_lg = NULL;
        p->largest = product;
      }

      if (product == p->largest && !push_factor(&p->factors_lg, i, j)) {
        goto fail;
      }
    }
  }

  if (p->smallest == -1) {
    snprintf(p->error, sizeof(p->error),
             "no palindrome with factors in the range %d to %d", from, to);
  }

  return p;
fail:
  free_product(p);
  return NULL;
}

void free_product(product_t *p) {
  if (!p) {
    return;
  }
  free_factors(p->factors_sm);
  free_factors(p->factors_lg);
  free(p);
}
