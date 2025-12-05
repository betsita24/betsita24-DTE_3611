#ifndef DTE3611_WEEK2_BELLMAN_FORD_H
#define DTE3611_WEEK2_BELLMAN_FORD_H

#include "../w1d5_graph_path_finding/operators.h"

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

// utils
#include "../utils/graph_utils.h"

// Boost
#include <boost/property_map/function_property_map.hpp>

namespace dte3611::graph::algorithms
{

  template <predef::concepts::graph::BidirectionalGraph            Graph_T,
            predef::concepts::graph::EdgeCapacityOperator<Graph_T> EdOp_T
            = operators::DefaultEdgeDistanceOperator<>>
  std::vector<std::vector<typename Graph_T::vertex_descriptor>>
  bellmanFordShortestPaths([[maybe_unused]] Graph_T const& graph,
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

        const double INF = std::numeric_limits<double>::max();

        std::map<Vertex, double> d;
        std::multimap<Vertex, Vertex> pred;

        for (auto [v, v_end] = boost::vertices(graph); v != v_end; ++v) {
            d.emplace(*v, (*v == start) ? 0.0 : INF);
        }

        auto [v_begin, v_end] = boost::vertices(graph);
        size_t vertex_count = std::distance(v_begin, v_end);

        bool updated = true;
        for (size_t i = 0; i < vertex_count - 1 && updated; ++i) {
            updated = false;

            for (auto u : boost::make_iterator_range(boost::vertices(graph))) {
                if (d[u] == INF) continue;

                for (auto edge : boost::make_iterator_range(boost::out_edges(u, graph))) {
                    Vertex v = boost::target(edge, graph);
                    double weight = static_cast<double>(distance_op(edge, graph));
                    double new_distance = d[u] + weight;

                    if (new_distance < d[v]) {
                        d[v] = new_distance;
                        pred.erase(v);
                        pred.emplace(v, u);
                        updated = true;
                    }
                    else if (new_distance == d[v]) {
                        pred.emplace(v, u);
                    }
                }
            }
        }






        if (d[goal] == INF) {
            return Paths{};
        }

        std::function<void(Vertex, Path&, std::set<Path>&)> buildPaths =
            [&](Vertex vertex, Path& currentPath, std::set<Path>& uniquePaths) {
                currentPath.push_back(vertex);

                if (vertex == start) {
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

} // namespace

#endif
