#include "utility.hpp"

#include <iostream>
#include <map>
#include <print>

int main() {
  // First precompute costs for every waypoint to any other waypoint.
  constexpr auto pattern = std::string("roygbv"); // Hardcoded pattern as an assumption based on the puzzle.
  std::map<std::pair<char, char>, size_t> waypoint_costs;
  for (int i = 0; i < pattern.size(); i++) {
    const auto character = pattern[i];

    for (int j = 0; j < pattern.size(); j++) {
      const auto index = (i + j) % pattern.size();
      const auto other_character = pattern[index];
      const auto cost = j == 0 ? pattern.size() : j;
      waypoint_costs[std::make_pair(character, other_character)] = cost;
    }
  }

  const auto lines = utility::read_file_as_lines("input/day2/input.txt");
  if (lines.empty()) {
    return 0;
  }

  // Now execute the program (Aka walk to each waypoint and summing up the cost to get there).
  const auto &input_program = lines.front();
  size_t distance = 0;
  char current_character = 'r';
  for (const auto next_character : input_program) {
    const auto it = waypoint_costs.find(std::make_pair(current_character, next_character));
    if (it == waypoint_costs.end()) {
      std::println(std::cerr, "Failed to find waypoint costs for characters: {}-{}!", current_character, next_character);
      continue;
    }

    distance += it->second;
    current_character = next_character;
  }

  std::println("Part 1: Total distance traveled by robot: {}", distance);

  return 0;
}
