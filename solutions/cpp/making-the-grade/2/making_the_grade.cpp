#include <algorithm>
#include <array>
#include <iterator>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

constexpr int failing_score = 40;
constexpr int perfect_score_value = 100;

// Round down all provided student scores.
std::vector<int> round_down_scores(std::vector<double> student_scores) {
  std::vector<int> rounded_scores;
  rounded_scores.reserve(student_scores.size());

  std::transform(student_scores.begin(), student_scores.end(),
                 std::back_inserter(rounded_scores),
                 [](double score) { return static_cast<int>(score); });

  return rounded_scores;
}

// Count the number of failing students out of the group provided.
int count_failed_students(std::vector<int> student_scores) {
  return static_cast<int>(
      std::count_if(student_scores.begin(), student_scores.end(),
                    [](int score) { return score <= failing_score; }));
}

// Create a list of grade thresholds based on the provided highest grade.
std::array<int, 4> letter_grades(int highest_score) {
  const int interval = (highest_score - failing_score) / 4;

  std::array<int, 4> thresholds;
  int threshold = failing_score + 1;

  for (int &t : thresholds) {
    t = threshold;
    threshold += interval;
  }

  return thresholds;
}

// Organize the student's rank, name, and grade information in ascending
// order.
std::vector<std::string>
student_ranking(std::vector<int> student_scores,
                std::vector<std::string> student_names) {
  // Tests _happen_ to pass because they're passed in sorted order, but I
  // assume the point of this was to sort them
  std::vector<std::size_t> order(student_scores.size());
  std::iota(order.begin(), order.end(), 0);

  // Sort order [0..n-1] based on the corresponding scores descending
  std::stable_sort(order.begin(), order.end(),
                   [&](std::size_t a, std::size_t b) {
                     return student_scores[a] > student_scores[b];
                   });

  std::vector<std::string> ranking;
  ranking.reserve(order.size());

  for (std::size_t rank = 0; rank < order.size(); ++rank) {
    const std::size_t i = order[rank];
    std::ostringstream entry;
    entry << rank + 1 << ". " << student_names[i] << ": " << student_scores[i];
    ranking.push_back(entry.str());
  }

  return ranking;
}

// Create a string that contains the name of the first student to make a
// perfect score on the exam.
std::string perfect_score(std::vector<int> student_scores,
                          std::vector<std::string> student_names) {
  const auto it = std::find(student_scores.begin(), student_scores.end(),
                            perfect_score_value);

  if (it == student_scores.end()) {
    return "";
  }

  return student_names[std::distance(student_scores.begin(), it)];
}
