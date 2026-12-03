#include <algorithm>
#include <fstream>
#include <print>
#include <unordered_map>
#include <vector>

auto part1(const char* arg) -> int
{
  std::ifstream infile {arg};
  const std::unordered_map<char, int> pos {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
  int dist {0};
  char prev {'r'};
  for (char curr {}; infile >> curr;) {
    int prev_pos {pos.at(prev)};
    int curr_pos {pos.at(curr)};
    if (curr_pos <= prev_pos) {
      curr_pos += pos.size();
    }
    dist += curr_pos - prev_pos;
    prev = curr;
  }
  return dist;
}

auto part2(const char* arg) -> int
{
  std::ifstream infile {arg};
  const std::unordered_map<char, int> pos {{'r', 6}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
  std::vector<char> chs;
  for (char ch {}; infile >> ch; chs.push_back(ch)) {}
  std::ranges::sort(chs, [&pos](char a, char b) -> bool { return pos.at(a) > pos.at(b); });

  int dist {0};
  char prev {'r'};
  for (char curr : chs) {
    int prev_pos {pos.at(prev)};
    int curr_pos {pos.at(curr)};
    if (curr_pos <= prev_pos) {
      curr_pos += pos.size();
    }
    dist += curr_pos - prev_pos;
    prev = curr;
  }
  return dist;
}

auto main(int argc, char* argv[]) -> int
{
  if (argc < 2) {
    return EXIT_FAILURE;
  }

  std::println("Part One: {}", part1(argv[1]));
  std::println("Part Two: {}", part2(argv[1]));
}
