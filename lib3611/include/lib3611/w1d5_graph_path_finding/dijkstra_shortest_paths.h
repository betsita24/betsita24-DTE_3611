#ifndef DTE3611_DAY5_DIJKSTRA_SHORTEST_PATHS_H
#define DTE3611_DAY5_DIJKSTRA_SHORTEST_PATHS_H

#include "operators.h"

// concepts
#include "../utils/concepts/graphs.h"
#include "../utils/concepts/operators.h"

// stl
#include <vector>
#include <queue>
#include <map>
#include <set>
#include <limits>
#include <algorithm>
#include <functional>

namespace dte3611::graph::algorithms
{

  template <predef::concepts::graph::BidirectionalGraph            Graph_T,
            predef::concepts::graph::EdgeDistanceOperator<Graph_T> EdOp_T
            = operators::DefaultEdgeDistanceOperator<>>
  std::vector<std::vector<typename Graph_T::vertex_descriptor>>
  dijkstraShortestPaths([[maybe_unused]] Graph_T const& graph,
                        [[maybe_unused]]
                        typename Graph_T::vertex_descriptor const& start,
                        [[maybe_unused]]
                        typename Graph_T::vertex_descriptor const& goal,
                        [[maybe_unused]] EdOp_T distance_op = EdOp_T())
  {

      using Vertex = typename Graph_T::vertex_descriptor;
      using Edge   = typename Graph_T::edge_descriptor;
      using Path   = std::vector<Vertex>;
      using Paths  = std::vector<Path>;
      constexpr double EPS = 1e-9;
      std::map<Vertex, double> pi;
      std::multimap<Vertex, Vertex> pred;

      for (auto [v, v_end] = boost::vertices(graph); v != v_end; ++v) {
          pi.emplace(*v, (*v == start) ? 0.0 : std::numeric_limits<double>::max());
      }

      auto cmp = [&pi](const Vertex& left, const Vertex& right) {
          return pi[left] > pi[right];
      };

      std::priority_queue<Vertex, std::vector<Vertex>, decltype(cmp)> prio_que(cmp);

      for (auto v : boost::make_iterator_range(boost::vertices(graph))) {
          prio_que.push(v);
      }

      while (!prio_que.empty()) {
          Vertex u = prio_que.top();
          prio_que.pop();

          for (auto edge : boost::make_iterator_range(boost::out_edges(u, graph))) {
              Vertex v = boost::target(edge, graph);

              double weight = static_cast<double>(distance_op(edge, graph));
              double new_distance = pi[u] + weight;

              if (new_distance + EPS < pi[v]) {
                  pi[v] = new_distance;
                  pred.erase(v);
                  pred.emplace(v, u);
                  prio_que.push(v);
              }
              else if (std::abs(new_distance - pi[v]) <= EPS) {
                  pred.emplace(v, u);
              }
          }
      }

      std::function<void(Vertex, Path&, std::set<Path>&)> buildPaths =
          [&](Vertex vertex, Path& currentPath, std::set<Path>& uniquePaths) {
              currentPath.push_back(vertex);

              if (pi[vertex] == 0.0) {
                  Path newPath(currentPath.rbegin(), currentPath.rend());
                  uniquePaths.insert(newPath);
              } else {
                  auto range = pred.equal_range(vertex);
                  for (auto it = range.first; it != range.second; ++it) {
                      buildPaths(it->second, currentPath, uniquePaths);
                  }
              }

              currentPath.pop_back();
          };

      std::set<Path> uniquePaths;
      Path currentPath;
      buildPaths(goal, currentPath, uniquePaths);

      Paths shortestPaths(uniquePaths.begin(), uniquePaths.end());

      for (auto& path : shortestPaths) {
          if (!path.empty() && path.front() == 0) {
              path.erase(path.begin());
          }
      }

      return shortestPaths;

  }


}   // namespace dte3611::graph::algorithms

#endif   // DTE3611_DAY5_DIJKSTRA_SHORTEST_PATHS_H
