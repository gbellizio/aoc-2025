#include <algorithm>
#include <fstream>
#include <mdspan>
#include <print>

auto data_reader = [](std::ifstream &is) {
  while (is.peek() != '\n') {
    is.seekg(1, std::ios_base::cur);
  }
  const auto line_width = static_cast<size_t>(is.tellg());

  is.seekg(0, std::ios_base::end);
  const auto lines =
      is.tellg() / line_width - 1; // assuming the last line is empty
  is.seekg(0, std::ios_base::beg);

  auto data = std::string{};
  data.reserve(lines * line_width);

  auto buffer = std::string{};
  while (getline(is, buffer, '\n')) {
    data.append(buffer);
  }

  return std::make_pair(data, line_width);
};

class Grid {
public:
  Grid(std::string data, const size_t columns)
    : m_data{std::move(data)},
      m_columns{columns},
      m_rows{std::size(m_data) / columns} {
  }

  [[nodiscard]] size_t rows() const { return m_rows; }
  [[nodiscard]] size_t columns() const { return m_columns; }

  [[nodiscard]] size_t count_accessible() const {
    const auto view = const_view(m_data.data(), m_rows, m_columns);
    auto result = size_t{};
    for (auto i = 0; i < m_rows; i++) {
      for (auto j = 0; j < m_columns; j++) {
        if (can_access(view, i, j)) {
          ++result;
        }
      }
    }
    return result;
  }

  [[nodiscard]] size_t remove_accessible() const {
    auto copy = m_data;
    auto view = mutable_view(copy.data(), m_rows, m_columns);
    auto count = size_t{0};
    auto removed = size_t{};
    do {
      removed = remove_accessible(view);
      count += removed;
    } while (removed != 0);

    return count;
  }

private:
  std::string m_data;
  size_t m_columns{};
  size_t m_rows{};

  using mutable_view = std::mdspan<char, std::dextents<size_t, 2> >;
  using const_view = std::mdspan<const char, std::dextents<size_t, 2> >;

  static bool can_access(const const_view &view,
                         const size_t row,
                         const size_t col) {
    // there must be a roll at given coordinates
    if (view[row, col] != '@') return false;

    const auto rows = view.extent(0);
    const auto cols = view.extent(1);
    auto adjacent_count = size_t{};

    // count adjacent rolls in upper row
    if (row > 0) {
      // upper left
      if (col > 0 && view[row - 1, col - 1] == '@') ++adjacent_count;
      // upper
      if (view[row - 1, col] == '@') ++adjacent_count;
      // upper right
      if (col < cols - 1 && view[row - 1, col + 1] == '@') ++adjacent_count;
    }

    // count adjacent rolls in current row
    if (col > 0 && view[row, col - 1] == '@') ++adjacent_count;
    if (col < cols - 1 && view[row, col + 1] == '@') ++adjacent_count;

    // count adjacent rolls in lower row
    if (row < rows - 1) {
      // lower left
      if (col > 0 && view[row + 1, col - 1] == '@') ++adjacent_count;
      // lower
      if (view[row + 1, col] == '@') ++adjacent_count;
      // lower right
      if (col < cols - 1 && view[row + 1, col + 1] == '@') ++adjacent_count;
    }

    return adjacent_count < 4;
  }

  static size_t remove_accessible(const mutable_view &view) {
    const auto rows = view.extent(0);
    const auto cols = view.extent(1);
    auto count = size_t{0};
    for (auto i = 0; i < rows; i++) {
      for (auto j = 0; j < cols; j++) {
        if (can_access(view, i, j)) {
          ++count;
          view[i, j] = 'x';
        }
      }
    }
    return count;
  }
};

int main(int argc, char *argv[]) {
  const auto file_path = argc == 1 ? INPUT_FILE_PATH : argv[1];

  auto is = std::ifstream{file_path};
  auto [data, column_size] = data_reader(is);
  auto grid = Grid{data, column_size};

  // part 1 solver
  std::println("part 1: {}", grid.count_accessible());

  // part 2 solver
  std::println("part 2: {}", grid.remove_accessible());

  return 0;
}
