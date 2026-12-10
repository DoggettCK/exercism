#include "nucleotide_count.h"

#include <map>
#include <string>

namespace nucleotide_count {

const std::map<char, int> count(std::string strand) {
  std::map<char, int> nucleotide_counts{{'A', 0}, {'C', 0}, {'G', 0}, {'T', 0}};

  for (const char nucleotide : strand) {
    if (nucleotide_counts.find(nucleotide) == nucleotide_counts.end()) {
      throw std::invalid_argument("Invalid nucleotide: " +
                                  std::string(1, nucleotide));
    }
    nucleotide_counts[nucleotide]++;
  }

  return nucleotide_counts;
}

} // namespace nucleotide_count
