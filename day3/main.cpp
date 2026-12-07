#include "utility.hpp"

#include <iostream>
#include <print>

int main() {
  const auto lines = utility::read_file_as_lines("input/day3/input.txt");

  {
    int squares = 0;
    for (size_t line_index = 0; line_index < lines.size(); line_index++) {
      const auto &line = lines[line_index];

      for (size_t character_index = 0; character_index < line.size(); character_index++) {
        if (line[character_index] != '#') continue;

        for (size_t other_character_index = character_index + 1; other_character_index < line.size(); other_character_index++) {
          if (line[other_character_index] != '#') continue;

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
  }

  {
    int squares = 0;
    for (int line_index = 0; line_index < lines.size(); line_index++) {
      const auto &line = lines[line_index];

      for (int character_index = 0; character_index < line.size(); character_index++) {
        if (line[character_index] != '#') continue;

        for (int other_line_index = line_index; other_line_index < lines.size(); other_line_index++) {
          const auto &other_line = lines[other_line_index];

          for (int other_character_index = character_index + 1; other_character_index < other_line.size(); other_character_index++) {
            if (other_line[other_character_index] != '#') continue;

            const auto character_diff = other_character_index - character_index;
            const auto line_diff = other_line_index - line_index;

            const auto first_candidate_line_index = line_index + character_diff;
            if (first_candidate_line_index >= lines.size()) continue;
            const auto &first_candidate_line = lines[first_candidate_line_index];

            const auto first_candidate_character_index = character_index - line_diff;
            if (first_candidate_character_index < 0 || first_candidate_character_index >= first_candidate_line.size()) continue;
            if (first_candidate_line[first_candidate_character_index] != '#') continue;

            const auto second_candidate_line_index = first_candidate_line_index + line_diff;
            if (second_candidate_line_index >= lines.size()) continue;
            const auto &second_candidate_line = lines[second_candidate_line_index];

            const auto second_candidate_character_index = first_candidate_character_index + character_diff;
            if (second_candidate_character_index >= second_candidate_line.size()) continue;
            if (second_candidate_line[second_candidate_character_index] != '#') continue;

            squares++;
          }
        }
      }
    }

    std::println("Part 2: Squares: {}", squares);
  }

  return 0;
}
