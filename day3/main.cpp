#include "utility.hpp"

#include <iostream>
#include <print>

int main() {
  const auto lines = utility::read_file_as_lines("input/day3/input.txt");

  int squares = 0;
  for (size_t line_index = 0; line_index < lines.size(); line_index++) {
    const auto &line = lines[line_index];

    for (size_t character_index = 0; character_index < line.size(); character_index++) {
      const auto character = line[character_index];
      if (character != '#') continue;

      for (size_t other_character_index = character_index + 1; other_character_index < line.size(); other_character_index++) {
        const auto other_character = line[other_character_index];
        if (other_character != '#') continue;

        const auto size = other_character_index - character_index;
        const auto other_line_index = line_index + size;
        if (other_line_index >= lines.size()) continue;

        const auto &other_line = lines[other_line_index];
        if (character_index >= other_line.size()) continue;
        if (other_line[character_index] != '#') continue;

        if (other_character_index >= other_line.size()) continue;
        if (other_line[other_character_index] != '#') continue;

        squares++;
      }
    }
  }

  std::println("Part 1: Squares: {}", squares);

  return 0;
}
