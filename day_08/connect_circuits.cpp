#include "line_reader.h"

#include <algorithm>
#include <complex>
#include <fstream>
#include <map>
#include <print>
#include <set>
#include <unordered_map>
#include <vector>

// using point = std::tuple<int, int, int>;
using point_t = std::array<int, 3>;
using point_container_t = std::vector<point_t>;

auto point_parser = [](const std::string_view line)-> point_t {
  auto v = std::array<int, 3>{};
  for (auto i = 0uz; const auto coord: line
                                       | std::views::split(',')
                                       | std::views::transform([](const auto token) {
                                         int n{};
                                         std::from_chars(token.begin(), token.end(), n);
                                         return n;
                                       })) {
    v[i++] = coord;
  }
  // return std::make_tuple(v[0], v[1], v[2]);
  return v;
};

/**
 * Weighted edge between two nodes i and j in a graph.
 */
struct weighted_edge {
  size_t i; // index of first node (point)
  size_t j; // index of second node (point)
  double weight;

  friend bool operator<(const weighted_edge &lhs, const weighted_edge &rhs) {
    return lhs.weight < rhs.weight;
  }
};

template<>
struct std::formatter<weighted_edge, char> : std::formatter<std::string, char> {
  template<class ParseContext>
  constexpr ParseContext::iterator parse(ParseContext &ctx) {
    return ctx.begin();
  }

  template<class FmtContext>
  FmtContext::iterator format(auto const &s, FmtContext &ctx) const {
    std::format_to(ctx.out(), "({},{}):{:.3f}", s.i, s.j, s.distance);
    return ctx.out();
  }
};

/**
 * Weighted undirected graph represented as a set edges.
 * Edges are unique i.e., since (i, j) is the same as (j, i),
 * for i != j, only (i, j) will be added.
 * Edge are sorted by weight.
*/
using weighted_graph_t = std::set<weighted_edge>;

/**
 * Build an undirected weighted graph from the given points.
 * The weight of an edge is the Euclidean distance between the two points.
 * @param points The points to build the graph from.
 * @return The weighted graph.
 */
auto build_weighted_graph(const point_container_t &points) {
  auto euclidean_distance = [](const point_t &p1, const point_t &p2) {
    return std::sqrt(std::pow(std::get<0>(p1) - std::get<0>(p2), 2)
                     + std::pow(std::get<1>(p1) - std::get<1>(p2), 2)
                     + std::pow(std::get<2>(p1) - std::get<2>(p2), 2));
  };

  auto graph = weighted_graph_t{};
  for (auto i = 0uz; i < points.size() - 1; ++i) {
    for (auto j = i + 1; j < points.size(); ++j) {
      graph.emplace(weighted_edge{i, j, euclidean_distance(points[i], points[j])});
    }
  }
  return graph;
}

/**
 * Finds the minimum spanning tree of the given weighted undirected graph
 * using Kruskal's algorithm.
 * @param graph a weighted undirected graph
 * @param num_points number of points in the input file
 * @param max_joins maxi
 * @return
 */
auto kruskal_mst(const weighted_graph_t &graph, const size_t num_points, const size_t max_joins) {
  using disjoint_set_t = std::unordered_map<size_t, size_t>;
  auto disjoint_set = disjoint_set_t{};

  auto find = [&](this auto &&self, size_t point_index) {
    if (auto [it, inserted] = disjoint_set.try_emplace(point_index, point_index);
      inserted || it->second == point_index) {
      return point_index;
    } else {
      it->second = self(it->second);
      return it->second;
    }
  };

  auto merge = [&](const size_t i, const size_t j) {
    disjoint_set[find(i)] = find(j);
  };

  auto part_1_result = 0uz;
  auto part_2_result = std::pair<size_t, size_t>{};
  auto connections = size_t{};
  for (const auto &[edge_idx, conn]: graph | std::views::enumerate) {
    if (edge_idx == max_joins) {
      auto sizes = std::vector<size_t>(num_points, {});
      for (auto p = 0; p < num_points; ++p) {
        sizes[find(p)]++;
      }
      std::ranges::sort(sizes, std::greater{});
      part_1_result = sizes[0] * sizes[1] * sizes[2];
    }
    if (find(conn.i) != find(conn.j)) {
      connections++;
      if (connections == num_points - 1) {
        part_2_result = std::make_pair(conn.i, conn.j);
      }
      merge(conn.i, conn.j);
    }
  }
  return std::make_pair(part_1_result, part_2_result);
}

int main(int argc, char *argv[]) {
  const auto file_path = argc == 1 ? INPUT_FILE_PATH : argv[1];

  auto is = std::ifstream{file_path};
  auto points = std::vector<point_t>{};
  for (auto point: line_reader_gen(is) | std::views::transform(point_parser)) {
    points.emplace_back(point);
  }

  using disjoint_set_t = std::unordered_map<int, int>;
  auto disjoint_set = disjoint_set_t{};

  // Distinguishing between example from full input
  const auto max_joins = size(points) == 20 ? 10 : size(points);
  const auto &[part_1, conn] = kruskal_mst(build_weighted_graph(points), size(points), max_joins);

  std::println("part 1: {}", part_1);
  std::println("part 2: {}", points[conn.first][0] * points[conn.second][0]);

  return 0;
}
