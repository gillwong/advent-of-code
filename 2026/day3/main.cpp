#include <fstream>
#include <print>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

auto main(int argc, char* argv[]) -> int
{
  if (argc < 2) {
    return EXIT_FAILURE;
  }

  std::ifstream infile {argv[1]};

  std::vector<std::pair<int, int>> trees;
  std::unordered_map<int, std::unordered_map<int, bool>> world;
  int row {0};
  for (std::string line; infile >> line; ++row) {
    for (int col {0}; col != line.length(); ++col) {
      if (line[col] == '#') {
        trees.emplace_back(row, col);
        world[row][col] = true;
      }
    }
  }

  int result1 {0};
  for (int i {0}; i != trees.size(); ++i) {
    auto [ri, ci] {trees[i]};
    for (int j {i + 1}; j != trees.size(); ++j) {
      auto [rj, cj] {trees[j]};
      if (rj == ri || cj == ci) {
        continue;
      }
      const int side {rj - ri};
      if (cj - ci != side) {
        continue;
      }
      if (world[ri][cj] && world[rj][ci]) {
        ++result1;
      }
    }
  }

  std::set<std::set<std::pair<int, int>>> squares;
  int result2 {0};
  for (int i {0}; i != trees.size(); ++i) {
    auto [ri, ci] {trees[i]};
    for (int j {i + 1}; j != trees.size(); ++j) {
      auto [rj, cj] {trees[j]};
      int dr {rj - ri};
      int dc {cj - ci};

      int rk {rj + dc};
      int ck {cj - dr};
      if (!world[rk][ck]) {
        continue;
      }

      int rl {rk - dr};
      int cl {ck - dc};
      if (!world[rl][cl]) {
        continue;
      }
      std::set<std::pair<int, int>> square {{ri, ci}, {rj, cj}, {rk, ck}, {rl, cl}};
      if (squares.insert(square).second) {
        ++result2;
      }
    }
  }

  std::println("Part One: {}", result1);
  std::println("Part Two: {}", result2);
}
