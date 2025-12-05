#ifndef MIN_COST_FIXTURE_H
#define MIN_COST_FIXTURE_H


#include "../gold/min_cost_gold.h"

// gtest
#include <gtest/gtest.h>

namespace dte3611::predef::testing::min_cost::fixtures
{

template <typename GoldGraph_T>
struct GoldGraphTestF : ::testing::Test {

    using GoldGraph = GoldGraph_T;

    using ::testing::Test::Test;
    ~GoldGraphTestF() override {}

    std::unique_ptr<GoldGraph> gold;

    void SetUp() final { gold = std::make_unique<GoldGraph>(); }
    void TearDown() final { gold.release(); }
};


// Min-cost max-flow testing fixtures
using MinCostMaxFlowDAGF = GoldGraphTestF<gold::MinCostMaxFlowDAG>;
using MinCostMaxFlowDAG2F = GoldGraphTestF<gold::MinCostMaxFlowDAG2>;
using CleaningCrewDAGF = GoldGraphTestF<gold::CleaningCrewDAG>;

}   // namespace dte3611::predef::testing::graph::fixtures


#endif // MIN_COST_FIXTURE_H
