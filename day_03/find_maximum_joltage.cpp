#include "line_reader.h"

#include <algorithm>
#include <print>
#include <vector>

using joltage_type = uint64_t;

auto char_to_joltage = [](const char c) {
  return static_cast<joltage_type>(c - '0');
};

auto ten_times = [](const joltage_type value) {
  return value * 10;
};

auto maximum_line_joltage_part1 = [](const std::string_view line) {
  const auto first_it = std::ranges::max_element(line.substr(0, std::size(line) - 1));
  const auto second_it = std::ranges::max_element(line.substr(std::distance(std::begin(line), first_it) + 1));
  return ten_times(char_to_joltage(*first_it)) + char_to_joltage(*second_it);
};

constexpr auto num_batteries = 12z;

auto maximum_line_joltage_part2 = [](const std::string_view line) {
  auto it = std::ranges::max_element(line.substr(0, std::size(line) - num_batteries + 1));
  auto result = char_to_joltage(*it);
  auto selected = 1z;
  while (selected < num_batteries) {
    const auto pos = std::distance(std::begin(line), it) + 1;
    const auto max_pos = std::size(line) - num_batteries + selected;
    it = std::ranges::max_element(line.substr(pos, max_pos - pos + 1));
    result = ten_times(result) + char_to_joltage(*it);
    ++selected;
  }
  // std::println("result: {}", result);
  return result;
};

int main(int argc, char *argv[]) {
  const auto file_path = argc == 1 ? INPUT_FILE_PATH : argv[1];

  // part 1 solver
  {
    auto is = std::ifstream{file_path};
    const auto result = std::ranges::fold_left(line_reader_gen(is)
                                               | std::views::transform(maximum_line_joltage_part1),
                                               joltage_type{}, std::plus<joltage_type>{});
    std::println("part 1: {}", result);
  }

  // part 2 solver
  {
    auto is = std::ifstream{file_path};
    const auto result = std::ranges::fold_left(line_reader_gen(is)
                                               | std::views::transform(maximum_line_joltage_part2),
                                               joltage_type{}, std::plus<joltage_type>{});
    std::println("part 2: {}", result);
  }

  return 0;
}
