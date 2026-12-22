#include "utility.hpp"

#include <optional>
#include <print>
#include <set>
#include <sstream>

int main() {
  const auto lines = utility::read_file_as_lines("input/day5/input.txt");

  enum class ButtonType {
    Append,
    Multiply,
    Divide,
    Replace,
    Octal,
    Backspace,
  };

  struct Button {
    ButtonType type = ButtonType::Append;
    int operandA = 0;
    int operandB = 0;
  };

  for (const auto &line : lines) {
    std::vector<Button> buttons;
    std::optional<char> last_character;
    for (const auto &character : line) {
      if (character == '[') {
        buttons.emplace_back();
      } else if (character == '*') {
        if (!buttons.empty()) {
          buttons.back().type = ButtonType::Multiply;
        }
      } else if (character == '/') {
        if (!buttons.empty()) {
          buttons.back().type = ButtonType::Divide;
        }
      } else if (character == '-') {
        if (!buttons.empty()) {
          buttons.back().type = ButtonType::Replace;
        }
      } else if (character == 'o') {
        if (!buttons.empty()) {
          buttons.back().type = ButtonType::Octal;
        }
      } else if (character == 'b') {
        if (!buttons.empty()) {
          buttons.back().type = ButtonType::Backspace;
        }
      } else if (character == '0' || character == '1' || character == '2' || character == '3' || character == '4' || character == '5' || character == '6' || character == '7' || character == '8' || character == '9') {
        if (!buttons.empty()) {
          const auto operand = character - '0';
          if (last_character.has_value() && last_character.value() == '>') {
            buttons.back().operandB = operand;
          } else {
            buttons.back().operandA = operand;
          }
        }
      }

      last_character = character;
    }

    const auto press_button = [](const Button &button, int &value) {
      switch (button.type) {
        case ButtonType::Append:
          value = value * 10 + button.operandA;
          return;
        case ButtonType::Multiply:
          value = value * button.operandA;
          return;
        case ButtonType::Divide:
          value = value / button.operandA;
          return;
        case ButtonType::Backspace:
          value = value / 10;
          return;
        default:
          break;
      }

      // There is probably a MUCH better way to do this without needing to converting to a string!
      switch (button.type) {
        case ButtonType::Replace: {
          std::stringstream string_stream;
          string_stream << value;
          auto string = string_stream.str();

          for (auto &character : string) {
            const auto number = character - '0';
            if (number == button.operandA) {
              character = static_cast<char>(static_cast<unsigned int>('0') + button.operandB);
            }
          }
          value = std::strtol(string.c_str(), nullptr, 10);
          break;
        }
        case ButtonType::Octal: {
          std::stringstream ss;
          ss << std::oct << value << std::endl;
          const auto string = ss.str();
          value = std::strtol(string.c_str(), nullptr, 10);
          break;
        }
        default:
          break;
      }
    };

    {
      std::set<int> seen;

      int sum = 0;
      for (const auto &button : buttons) {
        int value = 0;
        press_button(button, value);

        for (const auto &second_button : buttons) {
          int second_value = value;
          press_button(second_button, second_value);

          for (const auto &third_button : buttons) {
            int third_value = second_value;
            press_button(third_button, third_value);

            if (!seen.contains(third_value)) {
              sum += third_value;
              seen.insert(third_value);
            }
          }
        }
      }

      std::println("Part 1: Sum of three button presses: {}", sum);
    }

    {
      std::set<int> seen;

      const auto evaluate_buttons = [&buttons, &seen, &press_button](this const auto &self, int depth, int incoming_value) -> void {
        if (depth < 0) {
          return;
        }

        for (const auto &button : buttons) {
          int value = incoming_value;
          press_button(button, value);

          if (value < 10000 && value != incoming_value) {
            if (!seen.contains(value)) {
              seen.insert(value);
              self(depth - 1, value);
            }
          }
        };
      };

      evaluate_buttons(std::numeric_limits<int>::max(), 0);

      int sum = 0;
      for (const int value : seen) {
        sum += value;
      }

      std::println("Part 2: Sum of all possible buttons: {}", sum);
    }
  }

  return 0;
}
