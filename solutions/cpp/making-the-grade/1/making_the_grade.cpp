#include <array>
#include <cmath>
#include <numeric>
#include <string>
#include <vector>

// Round down all provided student scores.
std::vector<int> round_down_scores(std::vector<double> student_scores) {
  std::vector<int> rounded_scores;

  for (double score : student_scores) {
    rounded_scores.push_back(static_cast<int>(score));
  }

  return rounded_scores;
}

// Count the number of failing students out of the group provided.
int count_failed_students(std::vector<int> student_scores) {
  int failed = 0;

  for (int score : student_scores) {
    if (score <= 40) {
      failed++;
    }
  }

  return failed;
}

// Create a list of grade thresholds based on the provided highest grade.
std::array<int, 4> letter_grades(int highest_score) {
  std::array<int, 4> thresholds;

  int gap = ceil((highest_score - 41) / 4.0);

  for (int i = 0; i < 4; ++i) {
    thresholds[i] = 41 + gap * i;
  }

  return thresholds;
}

// Organize the student's rank, name, and grade information in ascending order.
std::vector<std::string>
student_ranking(std::vector<int> student_scores,
                std::vector<std::string> student_names) {
  // Tests _happen_ to pass because they're passed in sorted order, but I assume
  // the point of this was to sort them
  std::vector<int> indices = std::vector<int>(student_scores.size());
  std::iota(indices.begin(), indices.end(), 0);

  // Sort indices [0..n-1] based on the corresponding scores descending
  std::sort(indices.begin(), indices.end(), [&](int a, int b) {
    return student_scores[a] > student_scores[b];
  });

  std::vector<std::string> ranking;

  for (int rank = 0; rank < indices.size(); ++rank) {
    int i = indices[rank];
    std::string entry = std::to_string(rank + 1) + ". " + student_names[i] +
                        ": " + std::to_string(student_scores[i]);
    ranking.push_back(entry);
  }

  return ranking;
}

// Create a string that contains the name of the first student to make a perfect
// score on the exam.
std::string perfect_score(std::vector<int> student_scores,
                          std::vector<std::string> student_names) {
  for (int i = 0; i < student_scores.size(); ++i) {
    if (student_scores[i] == 100) {
      return student_names[i];
    }
  }

  return "";
}
