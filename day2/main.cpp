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

  const auto &input_program = lines.front();

  {
    // Now execute the program (Aka walk to each waypoint and summing up the cost to get there).

    size_t distance = 0;
    char last_character = 'r';
    for (const auto next_character : input_program) {
      const auto it = waypoint_costs.find(std::make_pair(last_character, next_character));
      if (it == waypoint_costs.end()) {
        std::println(std::cerr, "Failed to find waypoint costs for characters: {}-{}!", last_character, next_character);
        continue;
      }

      distance += it->second;
      last_character = next_character;
    }

    std::println("Part 1: Total distance traveled by robot: {}", distance);
  }

  {
    std::map<char, size_t> character_count;
    for (const auto &character : input_program) {
      character_count[character]++;
    }

    size_t distance = 0;
    char last_character = 'r';
    for (const auto _ : input_program) {
      char chosen_character = 'r';
      int max_cost = std::numeric_limits<int>::min();
      for (const auto potential_character : pattern) {
        if (character_count[potential_character] == 0) continue;

        const int cost = static_cast<int>(waypoint_costs[std::make_pair(last_character, potential_character)]);
        if (cost > max_cost) {
          max_cost = static_cast<int>(cost);
          chosen_character = potential_character;
        }
      }

      distance += max_cost;

      character_count[chosen_character]--;
      last_character = chosen_character;
    }

    std::println("Part 2: Max distance traveled by robot when rearranged: {}", distance);
  }

  return 0;
}
