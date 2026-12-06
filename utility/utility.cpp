#include "utility.hpp"

#include <fstream>

namespace utility {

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
