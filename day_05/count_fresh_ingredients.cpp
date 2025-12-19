#include "line_reader.h"

#include <algorithm>
#include <print>
#include <set>
#include <vector>

using ingredient_id = uint64_t;
using range = std::pair<ingredient_id, ingredient_id>;
using range_container = std::vector<range>;

auto range_parser = [](const std::string_view line) {
  const auto pos = line.find('-');
  auto first = ingredient_id{};
  auto last = ingredient_id{};
  std::from_chars(line.data(), line.data() + pos, first);
  std::from_chars(line.data() + pos + 1, line.data() + line.size(), last);

  return range{first, last};
};

auto ingredient_parser = [](const std::string_view line) {
  auto result = ingredient_id{};
  std::from_chars(line.data(), line.data() + line.size(), result);
  return result;
};

auto is_fresh = [](const range_container &ranges) {
  return [&](const ingredient_id id) {
    return std::ranges::any_of(ranges, [&](const auto &range) {
      return range.first <= id && id <= range.second;
    });
  };
};

auto merge_ranges = [](const range_container &ranges) {
  auto result = range_container{};
  auto reference = ranges.front();
  for (const auto &current: ranges | std::views::drop(1)) {
    if (reference.second < current.first) {
      // ranges do not overlap and can't be merged
      result.push_back(reference);
      reference = current;
    } else if (reference.second < current.second) {
      // ranges overlap and the current one is the widest
      reference.second = current.second;
    }
  }
  result.emplace_back(reference);
  return result;
};

auto count_ingredients = [](const range &r) {
  return r.second - r.first + 1;
};

auto print_ranges = [](const range_container &ranges) {
  for (const auto &range: ranges) {
    std::println("[{}:{}]", range.first, range.second);
  }
};


int main(int argc, char *argv[]) {
  const auto file_path = argc == 1 ? INPUT_FILE_PATH : argv[1];

  auto is = std::ifstream{file_path};

  auto ranges = line_reader_gen(is, stop_at_empty_line)
                | std::views::transform(range_parser)
                | std::ranges::to<range_container>();

  auto ingredients = line_reader_gen(is)
                     | std::views::transform(ingredient_parser);

  std::println("part 1: {}", std::ranges::count_if(ingredients, is_fresh(ranges)));

  // Numbers too high, enumeration is not efficient
  std::ranges::sort(ranges, std::less{}, &range::first);
  auto merged_ranges = merge_ranges(ranges);

  std::println("part 2: {}", std::ranges::fold_left(merged_ranges
                                                    | std::views::transform(count_ingredients),
                                                    uint64_t{},
                                                    std::plus{}));
  return 0;
}
