#include <algorithm>
#include <fstream>
#include <print>
#include <string>
#include <vector>

namespace {

  std::vector<std::string> read_file_as_lines(const char *file_name) {
    auto file_stream = std::fstream(file_name);

    std::string line;
    std::vector<std::string> lines;
    while (std::getline(file_stream, line)) {
      lines.push_back(line);
    }

    return lines;
  }

}

int main() {
  const auto lines = read_file_as_lines("input/day1/input.txt");

  std::vector<std::pair<int, int>> ids_with_count;

  for (const auto &line : lines) {
    const int id = std::strtol(line.c_str(), nullptr, 10);

    bool found = false;
    for (auto &[other_id, count] : ids_with_count) {
      if (id != other_id) continue;

      found = true;
      count++;
      break;
    }

    if (!found) {
      ids_with_count.emplace_back(id, 1);
    }
  }

  std::ranges::sort(ids_with_count, [](auto &a, auto &b) {
    return a.second > b.second;
  });

  int product_of_highest_3 = 1;
  for (size_t i = 0; i < std::min(ids_with_count.size(), 3ull); i++) {
    product_of_highest_3 *= ids_with_count[i].first;
  }

  std::print("Part 1: Product of 3 most common ids: {}", product_of_highest_3);
}
