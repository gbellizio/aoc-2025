#pragma once

#include <fstream>
#include <sstream>
#include <generator>
#include <string>
#include <string_view>

/*
 * Reads a line from the input stream, stores it into an internal buffer,
 * and returns a view over the buffer.
 */
inline auto line_reader = [](std::istream &is) {
  return [&, line = std::string{}]() mutable -> std::string_view {
    return std::getline(is, line, '\n') ? std::string_view{line.data(), line.size()} : std::string_view{};
  };
};

#ifdef  __cpp_lib_generator
using stop_predicate = std::add_pointer_t<bool(std::string_view)>;
inline auto stop_at_eof(const std::string_view) { return false; }
inline auto stop_at_empty_line(const std::string_view line) { return line.empty(); };

inline std::generator<std::string_view> line_reader_gen(std::istream &is,
                                                        stop_predicate &&p = stop_at_eof) {
  auto line = std::string{};

  while (std::getline(is, line, '\n') && !p(line)) {
    co_yield std::string_view{line.data(), line.size()};
  }
}
#endif
