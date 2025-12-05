#ifndef DTE3611_WEEK3_NETWORK_FLOW_H
#define DTE3611_WEEK3_NETWORK_FLOW_H

// concepts
#include "../utils/concepts/graphs.h"
#include "../utils/concepts/operators.h"

// stl
#include <vector>
#include <limits>
#include <algorithm>
#include <queue>

// boost
#include <boost/graph/edge_list.hpp>

#include "operators.h"

namespace dte3611::np::algorithms
{

  template <predef::concepts::graph::BidirectionalGraph Graph_T,
            predef::concepts::graph::EdgeCapacityOperator<Graph_T> EdCOp_T =
                graph::operators::DefaultEdgeCapacityOperator<>,
            predef::concepts::graph::EdgeCapacityOperator<Graph_T> EdFOp_T =
                graph::operators::DefaultEdgeFlowOperator<>>
  int maxFlow([[maybe_unused]] Graph_T& graph,
              [[maybe_unused]] typename Graph_T::vertex_descriptor const& source,
              [[maybe_unused]] typename Graph_T::vertex_descriptor const& sink,
              [[maybe_unused]] EdCOp_T capacity_op = EdCOp_T(),
              [[maybe_unused]] EdFOp_T flow_op = EdFOp_T()) {
    // Implement Ford-Fulkerson (method) for computing the maximum flow in a flow
    // network by augmenting path.
    // Note: Edmonds-Karp is a fully defined implementation of the Ford-Fulkerson
    // method.


    using Edge = typename Graph_T::edge_descriptor;
    using Vertex = typename Graph_T::vertex_descriptor;

    for (auto e : boost::make_iterator_range(boost::edges(graph))) {
        graph[e].flow = 0;
    }

    int maximum_flow = 0;
    const size_t n = boost::num_vertices(graph);

    while (true) {
        std::vector<Edge> parent(n);
        std::vector<int> parent_dir(n, 0);
        std::queue<Vertex> q;
        q.push(source);
        parent[source] = Edge();

        bool found_sink = false;

        while (!q.empty() && !found_sink) {
            Vertex u = q.front();
            q.pop();

            auto [ei, ei_end] = boost::out_edges(u, graph);
            for (; ei != ei_end; ++ei) {
                Vertex v = boost::target(*ei, graph);
                int residual = capacity_op(*ei, graph) - graph[*ei].flow;

                if (residual > 0 && parent[v] == Edge() && v != source) {
                    parent[v] = *ei;
                    parent_dir[v] = 1;
                    if (v == sink) {
                        found_sink = true;
                        break;
                    }
                    q.push(v);
                }
            }

            if (!found_sink) {
                auto [in_i, in_end] = boost::in_edges(u, graph);
                for (; in_i != in_end; ++in_i) {
                    Vertex v = boost::source(*in_i, graph);
                    if (graph[*in_i].flow > 0 && parent[v] == Edge() && v != source) {
                        parent[v] = *in_i;
                        parent_dir[v] = -1;
                        q.push(v);
                    }
                }
            }
        }

        if (!found_sink) break;

        const int INF = std::numeric_limits<int>::max();
        int bottleneck = INF;

        for (Vertex v = sink; v != source; ) {
            Edge e = parent[v];
            if (parent_dir[v] == 1) {
                bottleneck = std::min(bottleneck,
                                      capacity_op(e, graph) - graph[e].flow);
                v = boost::source(e, graph);
            } else {
                bottleneck = std::min(bottleneck, graph[e].flow);
                v = boost::target(e, graph);
            }
        }

        if (bottleneck <= 0 || bottleneck == INF) break;

        for (Vertex v = sink; v != source; ) {
            Edge e = parent[v];
            if (parent_dir[v] == 1) {
                graph[e].flow += bottleneck;
                v = boost::source(e, graph);
            } else {
                graph[e].flow -= bottleneck;
                v = boost::target(e, graph);
            }
        }

        maximum_flow += bottleneck;
    }

    return maximum_flow;
  }

  template <typename Graph_T>
  void cycleCanceling([[maybe_unused]] Graph_T& graph)
  {
    // 1. Find a feasible flow f   (Ford-Fulkerson maxflow in a related graph)
    // 2. REPEAT (until no augmenting cycles)
    //   2.1 Find an augmenting cycle C (Bellman-Ford in residual graph to detect negative cost cycles)
    //   2.2 Augment flow along C
  }

}   // namespace dte3611::graph::algorithms


#endif   // DTE3611_WEEK3_NETWORK_FLOW_H
