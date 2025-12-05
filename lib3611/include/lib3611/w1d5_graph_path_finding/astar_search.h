#ifndef DTE3611_DAY5_ASTAR_SEARCH_H
#define DTE3611_DAY5_ASTAR_SEARCH_H

#include "operators.h"

// concepts
#include "../utils/concepts/graphs.h"
#include "../utils/concepts/operators.h"

// stl
#include <vector>
#include <queue>
#include <map>
#include <set>
#include <functional>
#include <limits>

namespace dte3611::graph::algorithms
{

  template <
      predef::concepts::graph::BidirectionalGraph Graph_T,
      predef::concepts::graph::ShortestPathHeuristicOperator<Graph_T> HOp_T,
      predef::concepts::graph::EdgeDistanceOperator<Graph_T> EdOp_T =
          operators::DefaultEdgeDistanceOperator<>>
  std::vector<std::vector<typename Graph_T::vertex_descriptor>> aStarSearch(
      [[maybe_unused]] Graph_T const& graph,
      [[maybe_unused]] typename Graph_T::vertex_descriptor const& start,
      [[maybe_unused]] typename Graph_T::vertex_descriptor const& goal,
      [[maybe_unused]] HOp_T h_op,
      [[maybe_unused]] EdOp_T distance_op = EdOp_T()) {


      using Vertex = typename Graph_T::vertex_descriptor;
      using Path   = std::vector<Vertex>;
      using Paths  = std::vector<Path>;

      std::map<Vertex, double> g_score;
      std::map<Vertex, double> f_score;
      std::multimap<Vertex, Vertex> predecessors;
      std::set<Vertex> closed_set;

      for (auto [v, v_end] = boost::vertices(graph); v != v_end; ++v) {
          g_score[*v] = std::numeric_limits<double>::max();
          f_score[*v] = std::numeric_limits<double>::max();
      }

      g_score[start] = 0.0;
      f_score[start] = h_op(start, graph, goal);  // Fixed: pass all required arguments

      auto cmp = [&f_score](Vertex left, Vertex right) {
          return f_score[left] > f_score[right];
      };
      std::priority_queue<Vertex, std::vector<Vertex>, decltype(cmp)> open_set(cmp);
      open_set.push(start);

      while (!open_set.empty()) {
          Vertex current = open_set.top();
          open_set.pop();

          if (current == goal) {
              break;
          }

          if (closed_set.count(current)) {
              continue;
          }
          closed_set.insert(current);

          for (auto edge : boost::make_iterator_range(boost::out_edges(current, graph))) {
              Vertex neighbor = boost::target(edge, graph);

              if (closed_set.count(neighbor)) {
                  continue;
              }

              double edge_weight = static_cast<double>(distance_op(edge, graph));
              double tentative_g = g_score[current] + edge_weight;

              if (tentative_g < g_score[neighbor]) {
                  auto range = predecessors.equal_range(neighbor);
                  predecessors.erase(range.first, range.second);

                  predecessors.emplace(neighbor, current);
                  g_score[neighbor] = tentative_g;
                  f_score[neighbor] = tentative_g + h_op(neighbor, graph, goal);  // Fixed
                  open_set.push(neighbor);
              }
              else if (tentative_g == g_score[neighbor]) {
                  predecessors.emplace(neighbor, current);
              }
          }
      }

      if (g_score[goal] == std::numeric_limits<double>::max()) {
          return Paths{};
      }

      std::function<void(Vertex, Path&, Paths&)> buildAllPaths =
          [&](Vertex current, Path& current_path, Paths& all_paths) {
              current_path.push_back(current);

              if (current == start) {
                  Path final_path(current_path.rbegin(), current_path.rend());
                  all_paths.push_back(final_path);
              } else {
                  auto range = predecessors.equal_range(current);
                  for (auto it = range.first; it != range.second; ++it) {
                      buildAllPaths(it->second, current_path, all_paths);
                  }
              }

              current_path.pop_back();
          };

      Paths all_paths;
      Path temp_path;
      buildAllPaths(goal, temp_path, all_paths);


      for (auto& path : all_paths) {
          if (!path.empty() && path.front() == 0) {
              path.erase(path.begin());
          }
      }
      return all_paths;

  }

}   // namespace dte3611::graph::algorithms


#endif   // DTE3611_DAY5_ASTAR_SEARCH_H
