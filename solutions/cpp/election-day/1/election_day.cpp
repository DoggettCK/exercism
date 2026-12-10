#include <string>
#include <vector>

namespace election {

struct ElectionResult {
  std::string name{};
  int votes{};
};

int vote_count(const ElectionResult &result) { return result.votes; }

void increment_vote_count(ElectionResult &result, int votes) {
  result.votes += votes;
}

election::ElectionResult &
determine_result(std::vector<ElectionResult> &final_count) {
  int highest_votes = -1;
  int winner_index = -1;

  for (int i = 0; i < final_count.size(); i++) {
    if (final_count[i].votes > highest_votes) {
      highest_votes = final_count[i].votes;
      winner_index = i;
    }
  }

  final_count[winner_index].name =
      "President " + final_count[winner_index].name;
  return final_count[winner_index];
}
} // namespace election
