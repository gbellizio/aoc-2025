#include "line_reader.h"

#include <print>

constexpr auto start_position = 50;
constexpr auto dial_numbers = 100;

auto parser = [](const std::string_view line) {
  auto distance = 0;
  std::from_chars(line.data() + 1, line.data() + line.size(), distance);

  return line[0] == 'L' ? -distance : distance;
};

auto dial_solver = [](const int current_pos, const int distance) {
  auto new_pos = (current_pos + distance) % dial_numbers;
  if (new_pos < 0) new_pos = new_pos + dial_numbers;
  return new_pos;
};

auto decoder = [](auto &&reader, auto &&parser, auto &&password_method) {
  return [&reader, &parser, &password_method]() {
    size_t password = {};
    int last_pos = start_position;

    for (auto line = reader(); !line.empty(); line = reader()) {
      const auto distance = parser(line);
      std::print("current: {}, distance: {}", last_pos, distance);

      const auto [new_pos, increment] = password_method(last_pos, distance);
      last_pos = new_pos;
      password += increment;
      std::println(", new: {}, increment: {}, password: {}", last_pos, increment, password);
    }
    return password;
  };
};

/*
 * The following lambdas take a function object (dial_solver) that computes the new
 * dial position and return a new function object.
 * The returned function object takes the current dial position and a distance,
 * calls the dial_solver to compute the new dial position, and returns a pair
 * of integers: the first value is the new position computed by dial_solver, while
 * the second value is the number of increments for the password.
 */
auto part1_method = [](auto &&dial_solver) {
  return [&dial_solver](const int current_pos, const int distance) {
    const auto new_pos = dial_solver(current_pos, distance);
    return std::make_pair(new_pos, new_pos == 0 ? 1 : 0);
  };
};

auto part2_method = [](auto &&dial_solver) {
  return [&dial_solver](const int current_pos, const int distance) {
    const auto new_pos = dial_solver(current_pos, distance);

    auto spins = std::abs(distance) / dial_numbers;
    // increments the spins if the pointer crossed the zero
    if (current_pos != 0 && distance < 0 && current_pos + distance < 0) ++spins;
    if (current_pos != 0 && distance > 0 && current_pos + (distance % dial_numbers) > dial_numbers) ++spins;

    std::print(", spins: {}", spins);
    return std::make_pair(new_pos, new_pos == 0 && spins == 0 ? spins + 1 : spins);
  };
};

int main(int argc, char **argv) {
  const auto file_path = argc == 1 ? INPUT_FILE_PATH : argv[1];

  // part 1 solver
  {
    auto is = std::ifstream{file_path};
    auto part1_decoder = decoder(line_reader(is), parser, part1_method(dial_solver));
    std::println("part 1: {}", part1_decoder());
  }

  // part 2 solver
  {
    auto is = std::ifstream{file_path};
    auto part2_decoder = decoder(line_reader(is), parser, part2_method(dial_solver));
    std::println("part 2: {}", part2_decoder());
  }

  return 0;
}
