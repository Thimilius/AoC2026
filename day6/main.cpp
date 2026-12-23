#include "utility.hpp"

#include <array>
#include <map>
#include <print>
#include <set>

int main() {
  const auto lines = utility::read_file_as_lines("input/day6/input.txt");

  std::map<int, std::set<int>> lights;

  for (const auto &line : lines) {
    char *next = nullptr;
    const auto light = std::strtol(line.c_str(), &next, 10);
    if (!next || *next != '-') {
      continue;
    }

    while (next && *next != '\0') {
      next++; // Eat '-' or ','.
      const auto connection = std::strtol(next, &next, 10);

      lights[light].insert(connection);
      lights[connection].insert(light);
    }
  }

  const auto size = static_cast<int>(std::sqrt(lights.size()));

  std::vector<std::vector<int>> light_system;
  light_system.resize(size);
  for (auto &row : light_system) {
    row.resize(size);
  }

  int current_light = -1;
  for (const auto &[light, connections] : lights) {
    if (connections.size() == 2) {
      current_light = light;
      break;
    }
  }

  std::array previous_connections = {-1, -1};

  int depth = 0;
  while (depth < (size / 2)) {
    light_system[depth][depth] = current_light;

    const auto old_previous_connections = previous_connections;

    int i = 0;
    for (const auto &connection : lights[current_light]) {
      bool contains = false;
      for (const auto &previous_connection : old_previous_connections) {
        if (previous_connection == connection) {
          contains = true;
          break;
        }
      }

      if (contains) {
        continue;
      }

      previous_connections[i++] = connection;
    }

    for (const auto &[light, connections] : lights) {
      if (light == current_light) {
        continue;
      }

      bool has_connections = true;
      for (const auto &previous_connection : previous_connections) {
        bool found = false;
        for (const auto &connection : connections) {
          if (connection == previous_connection) {
            found = true;
            break;
          }
        }

        if (!found) {
          has_connections = false;
          break;
        }
      }

      if (has_connections) {
        current_light = light;
        break;
      }
    }

    depth++;
  }

  std::println("Part 1: Light in the middle: {}", current_light);

  return 0;
}
