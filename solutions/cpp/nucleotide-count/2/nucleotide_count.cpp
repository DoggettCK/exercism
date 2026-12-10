#include "nucleotide_count.h"

#include <stdexcept>
#include <string>

namespace nucleotide_count {

std::map<char, int> count(std::string_view strand) {
  std::map<char, int> counts{{'A', 0}, {'C', 0}, {'G', 0}, {'T', 0}};

  for (const char nucleotide : strand) {
    auto it = counts.find(nucleotide);

    if (it == counts.end()) {
      throw std::invalid_argument{std::string{"Invalid nucleotide: "} +
                                  nucleotide};
    }
    ++it->second;
  }

  return counts;
}

} // namespace nucleotide_count
