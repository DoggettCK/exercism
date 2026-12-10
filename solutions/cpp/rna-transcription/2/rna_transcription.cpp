#include "rna_transcription.h"

#include <algorithm>
#include <stdexcept>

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
    throw std::invalid_argument(std::string{"Invalid nucleotide: "} +
                                nucleotide);
  }
}

std::string to_rna(const std::string &dna_strand) {
  std::string rna_strand{dna_strand};
  std::transform(rna_strand.begin(), rna_strand.end(), rna_strand.begin(),
                 [](char nucleotide) { return to_rna(nucleotide); });
  return rna_strand;
}
} // namespace rna_transcription
