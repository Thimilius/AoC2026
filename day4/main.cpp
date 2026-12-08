#include "utility.hpp"

#include <map>
#include <optional>
#include <print>
#include <sstream>

int main() {
  const auto lines = utility::read_file_as_lines("input/day4/input.txt");

  const auto check_pattern = [](const std::string_view barcode, const std::string_view pattern) {
    const auto is_color = [](char c) {
      switch (c) {
        case 'r':
        case 'o':
        case 'y':
        case 'g':
        case 'b':
        case 'v':
          return true;
      }
      return false;
    };

    std::map<size_t, char> wildcard_replacements;
    for (size_t i = 0; i < barcode.size(); i += pattern.size()) {
      for (size_t j = 0; j < pattern.size() && (i + j) < barcode.size(); j++) {
        const auto barcode_character = barcode[i + j];
        const auto pattern_character = pattern[j];

        const auto barcode_is_color = is_color(barcode_character);
        const auto pattern_is_color = is_color(pattern_character);

        if (barcode_is_color && pattern_is_color && barcode_character != pattern_character) {
          return false;
        }

        if (barcode_is_color && !pattern_is_color) {
          const auto it = wildcard_replacements.find(j);
          if (it == wildcard_replacements.end()) {
            wildcard_replacements[j] = barcode_character;
          } else if (it->second != barcode_character) {
            return false;
          }
        }
      }
    }

    return true;
  };

  const auto count_instructions = [&check_pattern](const std::vector<std::string> &lines) {
    size_t instructions = 0;

    for (const auto &barcode : lines) {
      if (barcode.empty()) continue;

      auto pattern = std::string(&barcode[0], 1);

      auto valid = check_pattern(barcode, pattern);
      while (!valid && pattern.size() < barcode.size()) {
        pattern += barcode[pattern.size()];
        valid = check_pattern(barcode, pattern);
      }

      instructions += pattern.size();
    }

    return instructions;
  };

  std::println("Part 1: Minimal amount of instructions for each barcode: {}", count_instructions(lines));

  std::stringstream string_stream;
  for (const auto &line : lines) {
    string_stream << line;
  }

  std::println("Part 2: Minimal amount of instructions for single long barcode: {}", count_instructions({string_stream.str()}));

  return 0;
}
