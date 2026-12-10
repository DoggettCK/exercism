#include "rna_transcription.h"

#include <algorithm>

namespace rna_transcription {

char to_rna(const char nucleotide) {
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

std::string to_rna(const std::string &dna_strand) {
  std::string rna_strand;
  rna_strand.reserve(dna_strand.size());
  std::transform(dna_strand.begin(), dna_strand.end(),
                 std::back_inserter(rna_strand),
                 [](char c) { return to_rna(c); });
  return rna_strand;
}
} // namespace rna_transcription
