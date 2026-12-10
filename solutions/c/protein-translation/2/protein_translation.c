#include "protein_translation.h"
#include <string.h>

enum { STOP = -1, INVALID = -2 };

static const struct {
  const char codon[4];
  int acid;
} CODONS[] = {
    {"AUG", Methionine}, {"UUU", Phenylalanine}, {"UUC", Phenylalanine},
    {"UUA", Leucine},    {"UUG", Leucine},       {"UCU", Serine},
    {"UCC", Serine},     {"UCA", Serine},        {"UCG", Serine},
    {"UAU", Tyrosine},   {"UAC", Tyrosine},      {"UGU", Cysteine},
    {"UGC", Cysteine},   {"UGG", Tryptophan},    {"UAA", STOP},
    {"UAG", STOP},       {"UGA", STOP},
};

static int translate(const char *codon) {
  for (size_t i = 0; i < sizeof(CODONS) / sizeof(CODONS[0]); i++) {
    if (strncmp(codon, CODONS[i].codon, 3) == 0) {
      return CODONS[i].acid;
    }
  }
  return INVALID;
}

protein_t protein(const char *const rna) {
  protein_t result = {.valid = true};

  for (const char *codon = rna; *codon; codon += 3) {
    int acid = translate(codon);
    if (acid == STOP) {
      break;
    }
    if (acid == INVALID || result.count == MAX_AMINO_ACIDS) {
      return (protein_t){.valid = false};
    }
    result.amino_acids[result.count++] = (amino_acid_t)acid;
  }
  return result;
}
