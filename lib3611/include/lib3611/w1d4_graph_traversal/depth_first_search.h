#ifndef DTE3611_DAY4_DEPTH_FIRST_SEARCH_H
#define DTE3611_DAY4_DEPTH_FIRST_SEARCH_H


//stl
#include <stack>

// concepts
#include "../utils/concepts/graphs.h"

#include <boost/graph/adjacency_list.hpp>

namespace dte3611::graph::algorithms
{

  template <predef::concepts::graph::BidirectionalGraph Graph_T>
  std::vector<typename Graph_T::vertex_descriptor>
  depthFirstSearch([[maybe_unused]] Graph_T const& graph,
                   [[maybe_unused]]
                   typename Graph_T::vertex_descriptor const& start)
  {

      using VertexDescriptor = typename Graph_T::vertex_descriptor;
      using adj_iter_t = typename boost::graph_traits<Graph_T>::adjacency_iterator;

      std::vector<VertexDescriptor> result;

      std::set<VertexDescriptor> visited;

      std::stack<VertexDescriptor> s;

      s.push(start);

      while (!s.empty()) {
          VertexDescriptor u = s.top();
          s.pop();

          if (visited.find(u) != visited.end()) {
              continue;
          }

          result.push_back(u);
          visited.insert(u);

          std::pair<adj_iter_t, adj_iter_t> adj_vertices = boost::adjacent_vertices(u, graph);

          std::vector<VertexDescriptor> neighbors;
          for (auto it = adj_vertices.first; it != adj_vertices.second; ++it) {
              neighbors.push_back(*it);
          }

          std::sort(neighbors.rbegin(), neighbors.rend());

          for (const auto& v : neighbors) {
              if (visited.find(v) == visited.end()) {
                  s.push(v);
              }
          }
      }

      if (!result.empty() && result.front() == start) {
          result.erase(result.begin());
      }

      return result;
  }

}   // namespace dte3611::graph::algorithms


#endif   // DTE3611_DAY4_DEPTH_FIRST_SEARCH_H
