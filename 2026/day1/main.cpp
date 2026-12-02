#include <cstdlib>
#include <fstream>
#include <print>
#include <queue>
#include <unordered_map>

auto main(int argc, char* argv[]) -> int
{
  if (argc < 2) {
    return EXIT_FAILURE;
  }

  std::ifstream infile {argv[1]};
  std::unordered_map<int, int> count;
  for (int input {}; infile >> input; ++count[input]) {}

  using pint = std::pair<int, int>;
  std::priority_queue<pint> pq1;
  std::priority_queue<pint, std::vector<pint>, std::greater<>> pq2;
  for (auto [k, v] : count) {
    pq1.emplace(v, k);
    pq2.emplace(v, k);
  }

  int result1 {1};
  int result2 {1};
  for (int i {0}; i != 3 && !pq1.empty() && !pq2.empty(); ++i) {
    result1 *= pq1.top().second;
    pq1.pop();
    result2 *= pq2.top().second;
    pq2.pop();
  }

  std::println("Part One: {}", result1);
  std::println("Part Two: {}", result2);
}
