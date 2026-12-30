#include "robot_name.h"

#include <random>
#include <unordered_set>

namespace robot_name {
namespace {
static std::unordered_set<std::string> used_names;
static std::random_device rd;
static std::mt19937 gen{rd()};
static std::uniform_int_distribution<> letter_dist{0, 25};
static std::uniform_int_distribution<> digit_dist{0, 9};

static std::string generate_name() {
  std::string name;
  name.reserve(5);
  name.push_back('A' + letter_dist(gen));
  name.push_back('A' + letter_dist(gen));
  name.push_back('0' + digit_dist(gen));
  name.push_back('0' + digit_dist(gen));
  name.push_back('0' + digit_dist(gen));
  return name;
}
} // namespace

std::string get_unclaimed_name() {
  std::string name = generate_name();

  while (used_names.count(name) > 0) {
    name = generate_name();
  }

  used_names.insert(name);

  return name;
}

robot::robot() { reset(); }

std::string robot::name() const { return robot_name; }

void robot::reset() { robot_name = get_unclaimed_name(); }

} // namespace robot_name
