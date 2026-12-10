#include "nucleotide_count.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RESULT_SIZE 96

static const char NUCLEOTIDES[] = "ACGT";

char *count(const char *dna_strand) {
  char *result = malloc(RESULT_SIZE);
  if (!result) {
    return NULL;
  }
  result[0] = '\0';

  size_t counts[4] = {0};
  for (const char *p = dna_strand; *p; p++) {
    const char *match = strchr(NUCLEOTIDES, *p);
    if (!match) {
      return result; // invalid nucleotide, return empty string
    }
    counts[match - NUCLEOTIDES]++;
  }

  snprintf(result, RESULT_SIZE, "A:%zu C:%zu G:%zu T:%zu", counts[0], counts[1],
           counts[2], counts[3]);
  return result;
}
