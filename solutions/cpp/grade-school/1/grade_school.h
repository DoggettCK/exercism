#pragma once

#include <map>
#include <set>
#include <string>
#include <vector>

using roster_t = std::map<int, std::vector<std::string>>;
namespace grade_school {

class school {
public:
  void add(const std::string &name, int grade);
  [[nodiscard]] const roster_t &roster() const;
  [[nodiscard]] std::vector<std::string> grade(int grade) const;

private:
  roster_t students_by_grade_;
  std::set<std::string> all_students_;
};

} // namespace grade_school
