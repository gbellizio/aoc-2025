#include "day_02.h"

#include <fstream>

auto range_reader = [](std::istream &is) {
  return [&is, buffer = std::array<char, max_range_chars>{}] mutable {
    std::ranges::fill(buffer, 0);
    if (is.get(buffer.data(), buffer.size(), ',')) {
      is.get(); // consumes the tailing comma
      return std::string_view{buffer.data(), buffer.size()};
    }
    return std::string_view{};
  };
};

auto solver = [](auto &&range_reader, auto &&range_parser, auto &&invalid_id_aggregator) {
  uid_type sum = {};
  for (auto range = range_reader(); !range.empty(); range = range_reader()) {
    sum += invalid_id_aggregator(range_parser(range));
  }
  return sum;
};

int main(int argc, char *argv[]) {
  const auto file_path = argc == 1 ? INPUT_FILE_PATH : argv[1];
  //range_printer(range_reader(std::ifstream{file_path}), range_parser);

  // part 1 solver
  {
    auto is = std::ifstream{file_path};
    auto result = solver(range_reader(is), range_parser, sum_invalid_ids(is_invalid_id_part1));
    std::println("part 1: {}", result);
  }

  // part 2 solver
  {
    auto is = std::ifstream{file_path};
    auto result = solver(range_reader(is), range_parser, sum_invalid_ids(is_invalid_id_part2));
    std::println("part 2: {}", result);
  }

  return 0;
}
