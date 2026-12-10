#include "rna_transcription.h"
#include <stdlib.h>
#include <string.h>

static char complement(char nucleotide) {
  switch (nucleotide) {
  case 'G':
    return 'C';
  case 'C':
    return 'G';
  case 'T':
    return 'A';
  case 'A':
    return 'U';
  default:
    return '\0';
  }
}

char *to_rna(const char *dna) {
  if (!dna) {
    return NULL;
  }

  size_t length = strlen(dna);
  char *rna = malloc(length + 1);
  if (!rna) {
    return NULL;
  }

  for (size_t i = 0; i < length; i++) {
    rna[i] = complement(dna[i]);
    if (!rna[i]) {
      free(rna);
      return NULL;
    }
  }
  rna[length] = '\0';
  return rna;
}
