#include "line_reader.h"

#include <algorithm>
#include <print>
#include <ranges>
#include <vector>

auto get_operations_line = [](std::istream &is) {
  while (is.peek() != '+' && is.peek() != '*') {
    is.seekg(1, std::ios::cur);
  }

  auto operations = std::string{};
  getline(is, operations);
  is.seekg(0, std::ios::beg);

  return operations;
};

using operations_container = std::vector<uint8_t>;
using results_container = std::vector<uint64_t>;

// parse operation line and return a vector of uint8_t items where each item is:
//   0 if the operation is '+'
//   1 if the operation is '*'
auto parse_operations = [](const std::string_view operations) {
  auto result = operations
                | std::views::filter([](const char ch) { return ch == '+' || ch == '*'; })
                | std::views::transform([](const char ch) { return ch == '+' ? uint8_t{0} : uint8_t{1}; })
                | std::ranges::to<operations_container>();
  return result;
};

auto prepare_storage = [](const operations_container &operations) {
  auto result = results_container{};
  result.reserve(operations.size());
  std::ranges::copy(operations, std::back_inserter(result));

  return result;
};

auto parse_numbers = [](const size_t numbers_per_line) {
  return [=](const std::string_view line) {
    auto result = results_container(numbers_per_line);
    auto next = line.data() + line.find_first_not_of(' ');
    for (auto i = 0z; i < numbers_per_line; ++i) {
      auto [ptr, _] = std::from_chars(next, line.data() + line.size(), result[i]);
      next = line.data() + line.find_first_not_of(' ', ptr - line.data());
    };
    return result;
  };
};

using namespace std::literals;
auto stop_before_operations_line = [](const std::string_view line) {
  return line.find_first_of("+*"sv) != std::string_view::npos;
};

auto part_1_solver = [](std::istream &is) {
  const auto operations = parse_operations(get_operations_line(is));
  auto results = prepare_storage(operations);

  auto parser = parse_numbers(results.size());


  std::ranges::for_each(line_reader_gen(is, stop_before_operations_line)
                        | std::views::transform(parser)
                        | std::views::transform([&](const auto &numbers) {
                          for (auto i = 0z; const auto &number: numbers) {
                            results[i] = operations[i] == 0
                                         ? results[i] + number
                                         : results[i] * number;
                            ++i;
                          }
                          return true;
                        }), [](const auto &) {
  });

  return std::ranges::fold_left(results, uint64_t{}, std::plus{});
};

auto part_2_solver = [](std::istream &is) {
  const auto data = line_reader_gen(is, stop_at_empty_line)
                    | std::ranges::to<std::vector<std::string> >();

  // container of parsed operands
  // each element contains the operand encoded in a given column
  // at the end of the parsing, a value of zero will represent a column separator
  auto numbers = std::vector<uint64_t>(data.front().size(), {});

  // parse numbers
  for (const auto &line: data | std::views::take(data.size() - 1)) {
#if 0
    // reading from right
    for (auto i = numbers.size() - 1; const auto c: line | std::views::reverse) {
      numbers[i] = c != ' ' ? numbers[i] * 10 + (c - '0') : numbers[i];
      --i;
    }
#else
    // reading from left
    for (auto i = 0uz; const auto c: line) {
      numbers[i] = c != ' ' ? numbers[i] * 10 + (c - '0') : numbers[i];
      ++i;
    }
  }
#endif
  std::println("numbers: {}", numbers);

  const auto operations = parse_operations(data.back());
  std::println("operations: {}", operations);
  const auto sum = std::ranges::fold_left(numbers
                                             // splits the operands range using the zero value as separator
                                             // each subrange obtained is the set of numbers on a column
                                             // to combine with an operation
                                             | std::views::split(0)
                                             // adds a prefix to each subrange: 0 if the operation is +, 1 otherwise
                                             // each prefix is taken from the operations array
                                             // each index in the array correspond to the index of the current subrange
                                             | std::views::transform([&, i = 0](const auto &r) mutable {
                                               return std::make_pair(operations[i++], r);
                                             })
                                             // applies the operation on the operands in each range
                                             | std::views::transform([&](const auto &p) {
                                               const auto &[op, r] = p;
                                               auto result = uint64_t{};
                                               if (op) {
                                                 result = std::ranges::fold_left(r, uint64_t{1}, std::multiplies{});
                                               } else {
                                                 result = std::ranges::fold_left(r, uint64_t{}, std::plus{});
                                               }
                                               std::println("{}: {}", p, result);
                                               return result;
                                             }), uint64_t{}, std::plus{});
  return sum;
};

int main(int argc, char *argv[]) {
  const auto file_path = argc == 1 ? INPUT_FILE_PATH : argv[1];

  auto is = std::ifstream{file_path};
  std::println("part 1: {}", part_1_solver(is));

  is.seekg(0, std::ios::beg);
  std::println("part 2: {}", part_2_solver(is));
  return 0;
}
