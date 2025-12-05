#ifndef MIN_COST_H
#define MIN_COST_H

// boost
#include <boost/graph/adjacency_list.hpp>

// gtest
#include <gtest/gtest.h>

// stl
#include <concepts>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <random>

namespace dte3611::predef::testing::min_cost
{

namespace detail
{

namespace types
{

namespace properties
{

struct NodeProperties {
    std::string name;
    std::string type;
    int supply;
    int capacity;
    int hours_required;
    std::string role;

};

struct EdgeProperties {
    int flow;
    int capacity;
    int cost;
};

using GraphProperties = boost::no_property;

}   // namespace properties

using BidirectionalGraph
    = boost::adjacency_list<boost::vecS, boost::vecS, boost::bidirectionalS,
                            properties::NodeProperties,
                            properties::EdgeProperties,
                            properties::GraphProperties>;
using DirectedGraph
    = boost::adjacency_list<boost::vecS, boost::vecS, boost::directedS,
                            properties::NodeProperties,
                            properties::EdgeProperties,
                            properties::GraphProperties>;

}   // namespace types


template <typename GraphType_T>
struct GoldGraphTemplate {

    using Graph       = GraphType_T;
    using VP          = typename Graph::vertex_property_type;
    using EP          = typename Graph::edge_property_type;
    using VD          = typename Graph::vertex_descriptor;
    using ED          = typename Graph::edge_descriptor;
    using VDVector    = std::vector<VD>;
    using VDVecVector = std::vector<VDVector>;

    GoldGraphTemplate()          = default;
    virtual ~GoldGraphTemplate() = default;

    Graph& graph() { return m_graph; }

    Graph m_graph;
};

}   // namespace detail

namespace gold
{


class MinCostMaxFlowDAG
    : public detail::GoldGraphTemplate<detail::types::BidirectionalGraph> {

    using Base = detail::GoldGraphTemplate<detail::types::BidirectionalGraph>;

    VD A;
    VD B;
    VD C;
    VD D;
    VD E;
    VD F;
    VD S;
    VD T;

public:
    MinCostMaxFlowDAG()
    {
        // clang-format off
        /*!
       *         A  -->  D
       *
       *     ^   |  \    |   \
       *    /    v    v  v    v
       *
       * S  -->  B  -->  E  -->  T
       *
       *    \    |  \    |    ^
       *     v   v   v   v   /
       *
       *         C  -->  F
       */
        // clang-format on

        A = boost::add_vertex(VP{.name = "A" ,.supply=12}, m_graph);
        B = boost::add_vertex(VP{.name = "B",.supply=6}, m_graph);
        C = boost::add_vertex(VP{.name = "C",.supply=14}, m_graph);
        D = boost::add_vertex(VP{.name = "D",.supply=-3}, m_graph);
        E = boost::add_vertex(VP{.name = "E",.supply=-7}, m_graph);
        F = boost::add_vertex(VP{.name = "F",.supply=-22}, m_graph);

        // bgl has "implicit" alphanumeric child-ordering



        boost::add_edge(A, B, EP{.flow = 0, .capacity = 11, .cost = 4},
                        m_graph);
        boost::add_edge(A, D, EP{.flow = 0, .capacity = 5, .cost = 5}, m_graph);
        boost::add_edge(A, E, EP{.flow = 0, .capacity = 2, .cost = 12},
                        m_graph);

        boost::add_edge(B, C, EP{.flow = 0, .capacity = 9, .cost = 6}, m_graph);
        boost::add_edge(B, E, EP{.flow = 0, .capacity = 4, .cost = 4}, m_graph);
        boost::add_edge(B, F, EP{.flow = 0, .capacity = 2, .cost = 6}, m_graph);

        boost::add_edge(C, F, EP{.flow = 0, .capacity = 31, .cost = 3},
                        m_graph);

        boost::add_edge(D, E, EP{.flow = 0, .capacity = 18, .cost = 4},
                        m_graph);

        boost::add_edge(E, F, EP{.flow = 0, .capacity = 9, .cost = 5}, m_graph);

    }
    ~MinCostMaxFlowDAG() override {}


    VD const& a() const { return A; }
    VD const& b() const { return B; }
    VD const& c() const { return C; }
    VD const& d() const { return D; }
    VD const& e() const { return E; }
    VD const& f() const { return F; }


    //      VDVecVector shortestPathsAEGold() const { return {{B, E}}; }
    //      VDVecVector shortestPathsACGold() const { return {{B, E, F, C}}; }

    int minCostFlowGold() const { return 193; }
};

class MinCostMaxFlowDAG2
    : public detail::GoldGraphTemplate<detail::types::BidirectionalGraph> {

    using Base = detail::GoldGraphTemplate<detail::types::BidirectionalGraph>;

    VD W1, W2, W3, W4, W5, W6, W7, W8, W9, W10;
    VD W11, W12, W13, W14, W15, W16, W17, W18, W19, W20;
    VD W21, W22, W23, W24, W25, W26, W27, W28, W29, W30;
    VD W31, W32, W33, W34, W35, W36, W37, W38, W39, W40;
    VD W41, W42, W43, W44, W45, W46, W47, W48, W49, W50;
    VD J1, J2, J3, J4, J5, J6, J7, J8, J9, J10;
    VD J11, J12, J13, J14, J15, J16, J17, J18, J19, J20;
    VD J21, J22, J23, J24, J25, J26, J27, J28, J29, J30;

public:
    MinCostMaxFlowDAG2()
    {
        // clang-format off
        /*!
   *         A  -->  D
   *
   *     ^   |  \    |   \
   *    /    v    v  v    v
   *
   * S  -->  B  -->  E  -->  T
   *
   *    \    |  \    |    ^
   *     v   v   v   v   /
   *
   *         C  -->  F
   */
        // clang-format on

        W1 = boost::add_vertex(VP{.name = "A" ,.supply=12}, m_graph);
        W2 = boost::add_vertex(VP{.name = "B",.supply=13}, m_graph);
        W3 = boost::add_vertex(VP{.name = "C",.supply=14}, m_graph);
        W4 = boost::add_vertex(VP{.name = "D",.supply=23}, m_graph);
        W5 = boost::add_vertex(VP{.name = "E",.supply=7}, m_graph);
        W6 = boost::add_vertex(VP{.name = "F",.supply=22}, m_graph);
        W7 = boost::add_vertex(VP{.name = "A" ,.supply=18}, m_graph);
        W8 = boost::add_vertex(VP{.name = "B",.supply=15}, m_graph);
        W9 = boost::add_vertex(VP{.name = "C",.supply=6}, m_graph);
        W10 = boost::add_vertex(VP{.name = "D",.supply=24}, m_graph);
        W11 = boost::add_vertex(VP{.name = "A" ,.supply=9}, m_graph);
        W12 = boost::add_vertex(VP{.name = "B",.supply=8}, m_graph);
        W13 = boost::add_vertex(VP{.name = "C",.supply=20}, m_graph);
        W14 = boost::add_vertex(VP{.name = "D",.supply=32}, m_graph);
        W15 = boost::add_vertex(VP{.name = "E",.supply=17}, m_graph);
        W16 = boost::add_vertex(VP{.name = "F",.supply=19}, m_graph);
        W17 = boost::add_vertex(VP{.name = "A",.supply=13}, m_graph);
        W18 = boost::add_vertex(VP{.name = "B",.supply=26}, m_graph);
        W19 = boost::add_vertex(VP{.name = "C",.supply=14}, m_graph);
        W20 = boost::add_vertex(VP{.name = "D",.supply=3}, m_graph);
        W21 = boost::add_vertex(VP{.name = "A",.supply=12}, m_graph);
        W22 = boost::add_vertex(VP{.name = "B",.supply=11}, m_graph);
        W23 = boost::add_vertex(VP{.name = "C",.supply=19}, m_graph);
        W24 = boost::add_vertex(VP{.name = "D",.supply=23}, m_graph);
        W25 = boost::add_vertex(VP{.name = "E",.supply=7}, m_graph);
        W26 = boost::add_vertex(VP{.name = "F",.supply=22}, m_graph);
        W27 = boost::add_vertex(VP{.name = "A",.supply=12}, m_graph);
        W28 = boost::add_vertex(VP{.name = "B",.supply=16}, m_graph);
        W29 = boost::add_vertex(VP{.name = "C",.supply=14}, m_graph);
        W30 = boost::add_vertex(VP{.name = "D",.supply=5}, m_graph);
        W31 = boost::add_vertex(VP{.name = "A",.supply=8}, m_graph);
        W32 = boost::add_vertex(VP{.name = "B",.supply=7}, m_graph);
        W33 = boost::add_vertex(VP{.name = "C",.supply=1}, m_graph);
        W34 = boost::add_vertex(VP{.name = "D",.supply=13}, m_graph);
        W35 = boost::add_vertex(VP{.name = "E",.supply=17}, m_graph);
        W36 = boost::add_vertex(VP{.name = "F",.supply=22}, m_graph);
        W37 = boost::add_vertex(VP{.name = "A",.supply=12}, m_graph);
        W38 = boost::add_vertex(VP{.name = "B",.supply=17}, m_graph);
        W39 = boost::add_vertex(VP{.name = "C",.supply=18}, m_graph);
        W40 = boost::add_vertex(VP{.name = "D",.supply=8}, m_graph);
        W41 = boost::add_vertex(VP{.name = "A",.supply=12}, m_graph);
        W42 = boost::add_vertex(VP{.name = "B",.supply=8}, m_graph);
        W43 = boost::add_vertex(VP{.name = "C",.supply=14}, m_graph);
        W44 = boost::add_vertex(VP{.name = "D",.supply=10}, m_graph);
        W45 = boost::add_vertex(VP{.name = "E",.supply=17}, m_graph);
        W46 = boost::add_vertex(VP{.name = "F",.supply=12}, m_graph);
        W47 = boost::add_vertex(VP{.name = "A" ,.supply=22}, m_graph);
        W48 = boost::add_vertex(VP{.name = "B",.supply=12}, m_graph);
        W49 = boost::add_vertex(VP{.name = "C",.supply=19}, m_graph);
        W50 = boost::add_vertex(VP{.name = "D",.supply=23}, m_graph);
        J1 = boost::add_vertex(VP{.name = "C",.supply=-14}, m_graph);
        J2 = boost::add_vertex(VP{.name = "D",.supply=-3}, m_graph);
        J3 = boost::add_vertex(VP{.name = "E",.supply=-7}, m_graph);
        J4 = boost::add_vertex(VP{.name = "F",.supply=-22}, m_graph);
        J5 = boost::add_vertex(VP{.name = "A" ,.supply=-12}, m_graph);
        J6 = boost::add_vertex(VP{.name = "B",.supply=-6}, m_graph);
        J7 = boost::add_vertex(VP{.name = "C",.supply=-14}, m_graph);
        J8 = boost::add_vertex(VP{.name = "D",.supply=-13}, m_graph);
        J9 = boost::add_vertex(VP{.name = "E",.supply=-7}, m_graph);
        J10 = boost::add_vertex(VP{.name = "F",.supply=-2}, m_graph);
        J11 = boost::add_vertex(VP{.name = "C",.supply=-4}, m_graph);
        J12 = boost::add_vertex(VP{.name = "D",.supply=-8}, m_graph);
        J13 = boost::add_vertex(VP{.name = "E",.supply=-12}, m_graph);
        J14 = boost::add_vertex(VP{.name = "F",.supply=-2}, m_graph);
        J15 = boost::add_vertex(VP{.name = "A" ,.supply=-9}, m_graph);
        J16 = boost::add_vertex(VP{.name = "B",.supply=-6}, m_graph);
        J17 = boost::add_vertex(VP{.name = "C",.supply=-5}, m_graph);
        J18 = boost::add_vertex(VP{.name = "D",.supply=-9}, m_graph);
        J19 = boost::add_vertex(VP{.name = "E",.supply=-6}, m_graph);
        J20 = boost::add_vertex(VP{.name = "F",.supply=-7}, m_graph);
        J21 = boost::add_vertex(VP{.name = "C",.supply=-6}, m_graph);
        J22 = boost::add_vertex(VP{.name = "D",.supply=-5}, m_graph);
        J23 = boost::add_vertex(VP{.name = "E",.supply=-7}, m_graph);
        J24 = boost::add_vertex(VP{.name = "F",.supply=-11}, m_graph);
        J25 = boost::add_vertex(VP{.name = "A" ,.supply=-8}, m_graph);
        J26 = boost::add_vertex(VP{.name = "B",.supply=-6}, m_graph);
        J27 = boost::add_vertex(VP{.name = "C",.supply=-4}, m_graph);
        J28 = boost::add_vertex(VP{.name = "D",.supply=-13}, m_graph);
        J29 = boost::add_vertex(VP{.name = "E",.supply=-7}, m_graph);
        J30 = boost::add_vertex(VP{.name = "F",.supply=-12}, m_graph);
        // bgl has "implicit" alphanumeric child-ordering

        for (int w = 1; w <= 10; w++) {
            for (int j = 1; j <= 10; j++) {
                int cost = (w + j) % 10 + 1;  // Cost between 1-10
                int capacity = (w * j) % 15 + 5;  // Capacity between 5-19
                boost::add_edge(getWorker(w), getJob(j),
                                EP{.flow = 0, .capacity = capacity, .cost = cost}, m_graph);
            }
        }

        for (int w = 11; w <= 20; w++) {
            for (int j = 11; j <= 20; j++) {
                int cost = (w + j) % 8 + 3;  // Cost between 3-10
                int capacity = (w * j) % 20 + 10;  // Capacity between 10-29
                boost::add_edge(getWorker(w), getJob(j),
                                EP{.flow = 0, .capacity = capacity, .cost = cost}, m_graph);
            }
        }

        for (int w = 21; w <= 30; w++) {
            for (int j = 21; j <= 30; j++) {
                int cost = (w + j) % 12 + 2;  // Cost between 2-13
                int capacity = (w * j) % 25 + 15;  // Capacity between 15-39
                boost::add_edge(getWorker(w), getJob(j),
                                EP{.flow = 0, .capacity = capacity, .cost = cost}, m_graph);
            }
        }

        for (int w = 31; w <= 40; w++) {
            for (int j = 1; j <= 15; j++) {
                int cost = (w + j) % 15 + 5;  // Cost between 5-19
                int capacity = (w * j) % 30 + 20;  // Capacity between 20-49
                boost::add_edge(getWorker(w), getJob(j),
                                EP{.flow = 0, .capacity = capacity, .cost = cost}, m_graph);
            }
        }

        for (int w = 41; w <= 50; w++) {
            for (int j = 1; j <= 30; j++) {
                int cost = (w + j) % 20 + 8;  // Cost between 8-27
                int capacity = (w * j) % 40 + 25;  // Capacity between 25-64
                boost::add_edge(getWorker(w), getJob(j),
                                EP{.flow = 0, .capacity = capacity, .cost = cost}, m_graph);
            }
        }

        std::vector<std::pair<int, int>> crossConnections = {
            {1, 15}, {2, 20}, {3, 25}, {5, 30}, {8, 12},
            {11, 5}, {15, 8}, {20, 3}, {25, 18}, {30, 22},
            {35, 10}, {40, 28}, {45, 7}, {50, 13}
        };

        for (auto [worker, job] : crossConnections) {
            int cost = (worker + job) % 15 + 6;
            int capacity = (worker * job) % 35 + 15;
            boost::add_edge(getWorker(worker), getJob(job),
                            EP{.flow = 0, .capacity = capacity, .cost = cost}, m_graph);
        }

    }

    VD getWorker(int index) const {
        switch(index) {
        case 1: return W1; case 2: return W2; case 3: return W3; case 4: return W4; case 5: return W5;
        case 6: return W6; case 7: return W7; case 8: return W8; case 9: return W9; case 10: return W10;
        case 11: return W11; case 12: return W12; case 13: return W13; case 14: return W14; case 15: return W15;
        case 16: return W16; case 17: return W17; case 18: return W18; case 19: return W19; case 20: return W20;
        case 21: return W21; case 22: return W22; case 23: return W23; case 24: return W24; case 25: return W25;
        case 26: return W26; case 27: return W27; case 28: return W28; case 29: return W29; case 30: return W30;
        case 31: return W31; case 32: return W32; case 33: return W33; case 34: return W34; case 35: return W35;
        case 36: return W36; case 37: return W37; case 38: return W38; case 39: return W39; case 40: return W40;
        case 41: return W41; case 42: return W42; case 43: return W43; case 44: return W44; case 45: return W45;
        case 46: return W46; case 47: return W47; case 48: return W48; case 49: return W49; case 50: return W50;
        default: return W1;
        }
    }

    VD getJob(int index) const {
        switch(index) {
        case 1: return J1; case 2: return J2; case 3: return J3; case 4: return J4; case 5: return J5;
        case 6: return J6; case 7: return J7; case 8: return J8; case 9: return J9; case 10: return J10;
        case 11: return J11; case 12: return J12; case 13: return J13; case 14: return J14; case 15: return J15;
        case 16: return J16; case 17: return J17; case 18: return J18; case 19: return J19; case 20: return J20;
        case 21: return J21; case 22: return J22; case 23: return J23; case 24: return J24; case 25: return J25;
        case 26: return J26; case 27: return J27; case 28: return J28; case 29: return J29; case 30: return J30;
        default: return J1;
        }
    }
    ~MinCostMaxFlowDAG2() override {}



    //      VDVecVector shortestPathsAEGold() const { return {{B, E}}; }
    //      VDVecVector shortestPathsACGold() const { return {{B, E, F, C}}; }

    int minCostFlowGold() const { return 585; }
};



class CleaningCrewDAG
    : public detail::GoldGraphTemplate<detail::types::BidirectionalGraph> {

    using Base = detail::GoldGraphTemplate<detail::types::BidirectionalGraph>;


    VD C1, C2, C3;
    VD DC1, DC2;

    VD O1, O2, O3;
    VD O2_drive;

public:
    CleaningCrewDAG()
    {
        C1 = boost::add_vertex(VP{.name = "C1", .type = "cleaner", .supply = 8, .capacity = 8, .hours_required = 0, .role = "cleaner_only"}, m_graph);

        C2 = boost::add_vertex(VP{.name = "C2", .type = "cleaner", .supply = 8, .capacity = 8, .hours_required = 0, .role = "cleaner_only"}, m_graph);

        C3 = boost::add_vertex(VP{.name = "C3", .type = "cleaner", .supply = 8, .capacity = 8, .hours_required = 0, .role = "cleaner_only"}, m_graph);

        DC1 = boost::add_vertex(VP{.name = "DC1", .type = "driver_cleaner", .supply = 10, .capacity = 10, .hours_required = 0, .role = "both"}, m_graph);

        DC2 = boost::add_vertex(VP{.name = "DC2", .type = "driver_cleaner", .supply = 10, .capacity = 10, .hours_required = 0, .role = "both"}, m_graph);

        O1 = boost::add_vertex(VP{.name = "O1", .type = "local_job", .supply = -6, .capacity = 0, .hours_required = 6, .role = "cleaner_only"}, m_graph);

        O2 = boost::add_vertex(VP{.name = "O2", .type = "out_of_town_job", .supply = -9, .capacity = 0, .hours_required = 9, .role = "cleaner"}, m_graph);

        O3 = boost::add_vertex(VP{.name = "O3", .type = "local_job", .supply = -4, .capacity = 0, .hours_required = 4, .role = "cleaner_only"}, m_graph);

        O2_drive = boost::add_vertex(VP{.name = "O2_drive", .type = "driving_role", .supply = -5, .capacity = 0, .hours_required = 5, .role = "driver"}, m_graph);

        boost::add_edge(C1, O1, EP{.flow = 0, .capacity = 8, .cost = 15}, m_graph);
        boost::add_edge(C2, O1, EP{.flow = 0, .capacity = 8, .cost = 15}, m_graph);
        boost::add_edge(C3, O1, EP{.flow = 0, .capacity = 8, .cost = 15}, m_graph);

        boost::add_edge(C1, O3, EP{.flow = 0, .capacity = 8, .cost = 15}, m_graph);
        boost::add_edge(C2, O3, EP{.flow = 0, .capacity = 8, .cost = 15}, m_graph);
        boost::add_edge(C3, O3, EP{.flow = 0, .capacity = 8, .cost = 15}, m_graph);

        boost::add_edge(C1, O2, EP{.flow = 0, .capacity = 8, .cost = 15}, m_graph);
        boost::add_edge(C2, O2, EP{.flow = 0, .capacity = 8, .cost = 15}, m_graph);
        boost::add_edge(C3, O2, EP{.flow = 0, .capacity = 8, .cost = 15}, m_graph);

        boost::add_edge(DC1, O1, EP{.flow = 0, .capacity = 10, .cost = 20}, m_graph);
        boost::add_edge(DC2, O1, EP{.flow = 0, .capacity = 10, .cost = 20}, m_graph);

        boost::add_edge(DC1, O2, EP{.flow = 0, .capacity = 10, .cost = 20}, m_graph);
        boost::add_edge(DC2, O2, EP{.flow = 0, .capacity = 10, .cost = 20}, m_graph);

        boost::add_edge(DC1, O3, EP{.flow = 0, .capacity = 10, .cost = 20}, m_graph);
        boost::add_edge(DC2, O3, EP{.flow = 0, .capacity = 10, .cost = 20}, m_graph);

        boost::add_edge(DC1, O2_drive, EP{.flow = 0, .capacity = 10, .cost = 25}, m_graph);
        boost::add_edge(DC2, O2_drive, EP{.flow = 0, .capacity = 10, .cost = 25}, m_graph);

    }
    ~CleaningCrewDAG() override {}


    VD const& c1() const { return C1; }
    VD const& c2() const { return C2; }
    VD const& c3() const { return C3; }
    VD const& dc1() const { return DC1; }
    VD const& dc2() const { return DC2; }
    VD const& o1() const { return O1; }
    VD const& o2() const { return O2; }
    VD const& o3() const { return O3; }
    VD const& o2_drive() const { return O2_drive; }

    int minCostFlowGold() const { return 410; }


};



}   // namespace gold

}   // namespace dte3611::predef::testing::min_cost


#endif // MIN_COST_H
