#pragma once

#include <algorithm>
#include <charconv>
#include <limits>
#include <print>
#include <ranges>
#include <string_view>

using uid_type = uint64_t;
using range_type = std::pair<uid_type, uid_type>;

// Maximum number of digits that a uid_type value can have
constexpr auto max_digits = std::numeric_limits<uid_type>::digits10;
// Maximum number of characters needed to represent a range of uid_type
// in the form "first-last"
constexpr auto max_range_chars = max_digits * 2 + 1;


inline auto range_parser = [](const std::string_view view) {
  const auto pos = view.find('-');
  uid_type begin = {}, end = {};
  std::from_chars(view.data(), view.data() + pos, begin);
  std::from_chars(view.data() + pos + 1, view.data() + view.size(), end);
  return std::make_pair(begin, end);
};

inline auto sum_invalid_ids = [](auto &&is_invalid_id_predicate) {
  return [&](const range_type &range) {
    uid_type sum = {};
    for (auto uid = range.first; uid <= range.second; ++uid) {
      sum += is_invalid_id_predicate(uid) ? uid : 0;
    }
    return sum;
  };
};

// checks if the digits contained into the first half of
// the uid are the same of the digits in the second half
inline auto is_invalid_id_part1 = [](const uid_type uid) {
  std::array<char, max_digits> buffer{};
  const auto [ptr, _] = std::to_chars(buffer.data(), buffer.data() + max_digits, uid);
  const auto view = std::string_view(buffer.data(), ptr - buffer.data());

  // if the length is odd, uid can't be invalid
  if (view.length() % 2 != 0) return false;

  const auto half = view.size() / 2;
  return view.substr(0, half) == view.substr(half);
};

// checks if the uid is invalid by checking if its string representation
// consists of repeated patterns
inline auto is_invalid_id_part2 = [](const uid_type uid) {
  std::array<char, max_digits> buffer{};
  const auto [ptr, _] = std::to_chars(buffer.data(), buffer.data() + max_digits, uid);
  const auto view = std::string_view(buffer.data(), ptr - buffer.data());

  // the longest pattern can't be longer than the view.size() / 2;
  const auto half = view.size() / 2;

  // in each iteration, we try to find occurrences of patterns
  // with different lengths. Only patterns that perfectly fit
  // multiple times into the view are considered
  for (auto width = half; width >= 1; --width) {
    if (view.size() % width == 0) {
      const auto prefix = view.substr(0, width);
      const auto parts = view
                         | std::views::chunk(width)
                         | std::views::drop(1);
      if (std::ranges::all_of(parts,
                              [&](const auto part) {
                                return prefix == std::string_view{part.data(), part.size()};
                              })) {
        std::println("invalid id found {}", uid);
        return true;
      }
    }
  }
  return false;
};
