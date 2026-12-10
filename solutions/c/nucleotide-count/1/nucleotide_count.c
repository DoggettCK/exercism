#include "nucleotide_count.h"
#include <stdio.h>
#include <stdlib.h>

enum Nucleotide { A, C, G, T };
const size_t MAX_STRING_SIZE = 64;

char *count(const char *dna_strand) {
  char *result = (char *)malloc(MAX_STRING_SIZE);
  if (!result) {
    return NULL;
  }
  result[0] = '\0';
  int counts[4] = {0};

  for (int i = 0; dna_strand[i] != '\0'; i++) {
    switch (dna_strand[i]) {
    case 'A':
      counts[A]++;
      break;
    case 'C':
      counts[C]++;
      break;
    case 'G':
      counts[G]++;
      break;
    case 'T':
      counts[T]++;
      break;
    default:
      return result;
    }
  }

  snprintf(result, MAX_STRING_SIZE, "A:%d C:%d G:%d T:%d", counts[A], counts[C],
           counts[G], counts[T]);
  return result;
}
