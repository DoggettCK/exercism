#pragma once

#include <string>

namespace rna_transcription {

char to_rna(const char nucleotide);
std::string to_rna(const std::string &dna_strand);

} // namespace rna_transcription
