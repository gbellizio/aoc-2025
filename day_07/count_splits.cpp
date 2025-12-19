#include "line_reader.h"

#include <algorithm>
#include <fstream>
#include <print>
#include <vector>

auto print_step = [](const auto &beams, const auto line) {
  for (const auto b: beams) {
    std::print("{}", b);
  }
  std::println();
  std::println("{}", line);
};

auto part_1_solver = [](std::istream &is) {
  const auto emitter_line = *line_reader_gen(is).begin();
  auto beams = std::vector(emitter_line.size(), uint8_t{0});

  beams[emitter_line.find('S')] = 1;
  std::uint64_t count = {};

  for (const auto line: line_reader_gen(is)) {
    // print_step(beams, line);
    auto pos = 0uz;
    while ((pos = line.find('^', pos + 1)) != std::string_view::npos) {
      if (beams[pos] == 1) {
        beams[pos] = 0;
        beams[pos - 1] = beams[pos + 1] = 1;
        ++count;
      }
    }
  }
  return count;
};

auto part_2_solver = [](std::istream &is) {
  const auto emitter_line = *line_reader_gen(is).begin();
  auto beams = std::vector(emitter_line.size(), uint64_t{0});

  beams[emitter_line.find('S')] = 1;

  for (const auto line: line_reader_gen(is)) {
    // print_step(beams, line);
    auto pos = 0uz;
    while ((pos = line.find('^', pos + 1)) != std::string_view::npos) {
      if (beams[pos] != 0) {
        beams[pos - 1] += beams[pos];
        beams[pos + 1] += beams[pos];
        beams[pos] = 0;
      }
    }
  }
  return std::ranges::fold_left(beams, uint64_t{}, std::plus{});
};

int main(int argc, char *argv[]) {
  const auto file_path = argc == 1 ? INPUT_FILE_PATH : argv[1]; {
    auto is = std::ifstream{file_path};
    std::println("part 1: {}", part_1_solver(is));
  } {
    auto is = std::ifstream{file_path};
    std::println("part 2: {}", part_2_solver(is));
  }

  return 0;
}
