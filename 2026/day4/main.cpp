#include <cstdlib>
#include <fstream>
#include <print>
#include <string>

auto part1(const char* arg) -> int
{
  std::ifstream infile {arg};
  int result {0};
  for (std::string line; infile >> line;) {
    int len {1};
    while (len != line.length()) {
      std::string sub {line.substr(0, len)};

      bool found {true};
      for (int i {0}; i != line.length(); ++i) {
        const char ch {line[i]};
        char& sub_ch {sub[i % sub.length()]};
        if (ch == '?') {
          continue;
        }
        if (sub_ch == '?') {
          sub_ch = ch;
          continue;
        }
        if (ch != sub_ch) {
          found = false;
          break;
        }
      }

      if (found) {
        break;
      }
      ++len;
    }
    result += len;
  }
  return result;
}

auto part2(const char *arg) -> int
{
  std::ifstream infile {arg};
  std::string barcode;
  for (std::string line; infile >> line; barcode += line) {}

  for (int len{1}; len != barcode.length(); ++len) {
    std::string sub{barcode.substr(0, len)};

    bool found{true};
    for (int i{0}; i != barcode.length(); ++i) {
      const char ch{barcode[i]};
      char &sub_ch{sub[i % sub.length()]};
      if (ch == '?') {
        continue;
      }
      if (sub_ch == '?') {
        sub_ch = ch;
        continue;
      }
      if (ch != sub_ch) {
        found = false;
        break;
      }
    }

    if (found) {
      return len;
    }
  }
  return -1;
}

auto main(int argc, char* argv[]) -> int
{
  if (argc < 2) {
    return EXIT_FAILURE;
  }

  std::println("Part One: {}", part1(argv[1]));
  std::println("Part Two: {}", part2(argv[1]));
}
