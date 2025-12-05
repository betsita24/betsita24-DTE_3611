#ifndef DTE3611_W3_MIN_COST_FLOW_H
#define DTE3611_W3_MIN_COST_FLOW_H

// concepts
#include "../utils/concepts/graphs.h"
#include "../utils/concepts/operators.h"

// stl
#include <vector>
#include <map>
#include <limits>
#include <algorithm>
#include <climits>

// boost
#include <boost/graph/edge_list.hpp>
#include <boost/range/iterator_range.hpp>

#include "network_flow.h"
#include "operators.h"

namespace dte3611::np::algorithms
{

template <typename Graph_T,
         typename Vertex= typename Graph_T::vertex_descriptor>
std::vector<Vertex>
bellmanFordNegativeCycle(const Graph_T& graph,Vertex source)
{
    std::map<Vertex,int> dist;
    std::map<Vertex,Vertex> pred;
    std::vector<Vertex> cycle;
    for (auto v : boost::make_iterator_range(boost::vertices(graph))) {
        if(v==source) {
            dist[v]=0;
        }
        else dist[v]=INT_MAX;
    }
    auto count=boost::num_vertices(graph);
    for(auto i=0;i<count-1;i++){
        for(auto e:boost::make_iterator_range(boost::edges(graph))){
            auto u=boost::source(e,graph);
            auto v=boost::target(e,graph);
            if (dist[u] != INT_MAX && dist[v] > dist[u] + graph[e].cost)
            {
                dist[v]=dist[u]+graph[e].cost;
                pred[v]=u;
            }
        }
    }
    for(auto e:boost::make_iterator_range(boost::edges(graph))){
        auto u=boost::source(e,graph);
        auto v=boost::target(e,graph);
        if (dist[u] != INT_MAX && dist[v] > dist[u] + graph[e].cost){
            for (int i = 0; i < count; i++)
                v = pred[v];
            auto start=v;
            cycle.push_back(start);
            v=pred[start];
            while(v!=start){
                cycle.push_back(v);
                v=pred[v];
            }
            cycle.push_back(v);
            return cycle;
        }
    }

    return cycle;
}



template <predef::concepts::graph::BidirectionalGraph Graph_T>
int minCostFlow(Graph_T& graph)
{
    using Vertex = typename Graph_T::vertex_descriptor;
    Graph_T Gr = graph;

    Vertex source = boost::add_vertex(Gr);
    Vertex sink   = boost::add_vertex(Gr);

    for (auto v : boost::make_iterator_range(boost::vertices(graph))) {
        if (graph[v].supply > 0) {
            auto e = boost::add_edge(source, v, Gr).first;
            Gr[e].capacity = graph[v].supply;
            Gr[e].flow     = 0;
            Gr[e].cost     = 0;
        } else if (graph[v].supply < 0) {
            auto e = boost::add_edge(v, sink, Gr).first;
            Gr[e].capacity = -graph[v].supply;
            Gr[e].flow     = 0;
            Gr[e].cost     = 0;
        }
    }

    maxFlow(Gr, source, sink);

    while (true) {
        Graph_T gf;

        for (std::size_t i = 0; i < boost::num_vertices(Gr); i++)
        {
            boost::add_vertex(gf);
        }

        for (auto e : boost::make_iterator_range(boost::edges(Gr)))
        {
            Vertex u = boost::source(e, Gr);
            Vertex v = boost::target(e, Gr);

            int capacity = Gr[e].capacity;
            int flow     = Gr[e].flow;

            int residual_fw = capacity - flow;
            int residual_bw = flow;

            if (residual_fw > 0)
            {
                auto [re, _] = boost::add_edge(u, v, gf);
                gf[re].capacity = residual_fw;
                gf[re].cost=Gr[e].cost;
            }

            if (residual_bw > 0)
            {
                auto [re, _] = boost::add_edge(v, u, gf);
                gf[re].capacity = residual_bw;
                gf[re].cost=-Gr[e].cost;

            }
        }

        auto cycle = bellmanFordNegativeCycle(gf,*boost::vertices(gf).first);
        std::reverse(cycle.begin(), cycle.end());


        if (cycle.empty()) {
            break;
        }


        int bottleneck = INT_MAX;

        for (auto i = 0; i + 1 < cycle.size(); i++) {
            Vertex u = cycle[i];
            Vertex v = cycle[i + 1];

            for (auto e : boost::make_iterator_range(boost::out_edges(u, gf))) {
                if (boost::target(e, gf) == v) {
                    int res_cap = gf[e].capacity;
                    if (res_cap > 0) {
                        bottleneck = std::min(bottleneck, res_cap);
                    }
                }
            }
        }

        if (bottleneck <= 0 || bottleneck == INT_MAX) {
            break;
        }


        for (auto i = 0; i + 1 < cycle.size(); i++) {
            Vertex u = cycle[i];
            Vertex v = cycle[i + 1];
            bool applied = false;
            for (auto e : boost::make_iterator_range(boost::out_edges(u, Gr)))
            {
                if (boost::target(e, Gr) == v) {
                    Gr[e].flow += bottleneck;
                    applied = true;
                    break;
                }}  if (!applied) {
                for (auto e : boost::make_iterator_range(boost::out_edges(v, Gr))) {
                    if (boost::target(e, Gr) == u) {

                        Gr[e].flow -= bottleneck;
                        break;
                    }
                }
            }


        }
    }


    int total_cost = 0;

    for (auto e : boost::make_iterator_range(boost::edges(Gr))) {
        if (Gr[e].capacity > 0 && Gr[e].flow > 0 && Gr[e].cost != 0) {
            total_cost += Gr[e].flow * Gr[e].cost;
        }
    }


    return total_cost;
}

}   // namespace dte3611::np::algorithms

#endif   // DTE3611_W3_MIN_COST_FLOW_H
