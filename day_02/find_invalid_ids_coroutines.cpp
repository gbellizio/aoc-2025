#include "day_02.h"

#include <fstream>
#include <generator>

std::generator<std::string_view> range_reader(std::istream &m_is) {
  std::array<char, max_range_chars> m_buffer = {};

  while (m_is.get(m_buffer.data(), m_buffer.size(), ',')) {
    m_is.get(); // consumes the tailing comma
    co_yield std::string_view{m_buffer.data()};
    std::ranges::fill(m_buffer, 0);
  }
}

int main(int argc, char *argv[]) {
  const auto file_path = argc == 1 ? INPUT_FILE_PATH : argv[1];

  // part 1
  {
    auto is = std::ifstream{file_path};
    auto result = std::ranges::fold_left(range_reader(is)
                                         | std::views::transform(range_parser)
                                         | std::views::transform(sum_invalid_ids(is_invalid_id_part1)),
                                         0z, std::plus<uid_type>{});

    std::println("part 1: {}", result);
  }

  // part 2
  {
    auto is = std::ifstream{file_path};
    auto result = std::ranges::fold_left(range_reader(is)
                                         | std::views::transform(range_parser)
                                         | std::views::transform(sum_invalid_ids(is_invalid_id_part2)),
                                         0z, std::plus<uid_type>{});

    std::println("part 2: {}", result);
  }

  return 0;
}
