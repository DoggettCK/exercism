#include "robot_name.h"

#include <random>
#include <string>
#include <unordered_set>

namespace robot_name {
namespace {
std::unordered_set<std::string> used_names;
std::mt19937 gen{std::random_device{}()};

char random_char(char first, char last) {
  std::uniform_int_distribution<> dist{first, last};
  return static_cast<char>(dist(gen));
}

std::string generate_name() {
  return {
      random_char('A', 'Z'), random_char('A', 'Z'), random_char('0', '9'),
      random_char('0', '9'), random_char('0', '9'),
  };
}

std::string claim_unique_name() {
  std::string name;

  do {
    name = generate_name();
  } while (!used_names.insert(name).second);

  return name;
}
} // namespace

robot::robot() : name_{claim_unique_name()} {}

const std::string &robot::name() const { return name_; }

void robot::reset() { name_ = claim_unique_name(); }

} // namespace robot_name
