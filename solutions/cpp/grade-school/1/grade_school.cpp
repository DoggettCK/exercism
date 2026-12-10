#include "grade_school.h"

#include <algorithm>

namespace grade_school {

void school::add(const std::string &name, int grade) {
  if (!all_students_.insert(name).second) {
    return;
  }
  auto &students = students_by_grade_[grade];
  auto it = std::lower_bound(students.begin(), students.end(), name);

  if (it == students.end() || *it != name) {
    students.insert(it, name);
  }
}

const roster_t &school::roster() const { return students_by_grade_; }

std::vector<std::string> school::grade(int grade) const {
  auto it = students_by_grade_.find(grade);
  if (it != students_by_grade_.end()) {
    return it->second;
  }
  return {};
}

} // namespace grade_school
