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

  const auto ids_size = static_cast<int>(ids_with_count.size());

  int64_t product_of_highest_3 = 1;
  for (int i = 0; i < std::min(ids_size, 3); i++) {
    product_of_highest_3 *= ids_with_count[i].first;
  }

  std::println("Part 1: Product of 3 most common ids: {}", product_of_highest_3);

  int64_t product_of_lowest_3 = 1;
  for (int i = ids_size - 1; i >= 0 && i >= ids_size - 3; i--) {
    product_of_lowest_3 *= ids_with_count[i].first;
  }

  std::println("Part 2: Product of 3 least common ids: {}", product_of_lowest_3);
}
