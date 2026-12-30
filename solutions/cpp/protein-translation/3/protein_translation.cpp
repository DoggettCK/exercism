#include "protein_translation.h"

#include <stdexcept>
#include <unordered_map>

namespace protein_translation {
namespace {
const std::string stop{"STOP"};

const std::unordered_map<std::string, std::string> codon_to_protein{
    {"AUG", "Methionine"},
    {"UUU", "Phenylalanine"},
    {"UUC", "Phenylalanine"},
    {"UUA", "Leucine"},
    {"UUG", "Leucine"},
    {"UCU", "Serine"},
    {"UCC", "Serine"},
    {"UCA", "Serine"},
    {"UCG", "Serine"},
    {"UAU", "Tyrosine"},
    {"UAC", "Tyrosine"},
    {"UGU", "Cysteine"},
    {"UGC", "Cysteine"},
    {"UGG", "Tryptophan"},
    {"UAA", stop},
    {"UAG", stop},
    {"UGA", stop},
};
} // namespace

enum class Codon { Unknown, Stop, Protein };

std::vector<std::string> proteins(const std::string &rna_sequence) {
  std::vector<std::string> result;

  for (std::size_t i = 0; i + 3 <= rna_sequence.size(); i += 3) {
    const std::string codon = rna_sequence.substr(i, 3);

    auto it = codon_to_protein.find(codon);
    if (it == codon_to_protein.end()) {
      throw std::domain_error("Invalid codon: " + codon);
    }

    if (it->second == stop) {
      break;
    }

    result.push_back(it->second);
  }

  return result;
}

} // namespace protein_translation
