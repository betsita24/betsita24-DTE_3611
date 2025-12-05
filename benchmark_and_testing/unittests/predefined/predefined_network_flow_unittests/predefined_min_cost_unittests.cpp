// Unit test utils
#include <predefined_utils/testing/fixtures/min_cost_fixture.h>

// Week 3 network flow library
#include <lib3611/w3_network_flow/min_cost_flow.h>

// gtest
#include <gtest/gtest.h>   // googletest header file

// stl
#include <vector>

// Qualify predefined fixtures
using namespace dte3611::predef::testing::min_cost::fixtures;

namespace alg = dte3611::np::algorithms;

TEST_F(MinCostMaxFlowDAGF, MinCostMaxFlowDemo)
{
    auto max_flow = alg::minCostFlow(gold->graph());
    auto gold_flow = gold->minCostFlowGold();
    EXPECT_EQ(max_flow, gold_flow);
}


TEST_F(MinCostMaxFlowDAG2F, MinCostMaxFlowDemo1)
{
    auto max_flow = alg::minCostFlow(gold->graph());
    auto gold_flow = gold->minCostFlowGold();
    EXPECT_EQ(max_flow, gold_flow);
}

TEST_F(CleaningCrewDAGF, MinCostMaxFlowDemo2)
{
    auto max_flow = alg::minCostFlow(gold->graph());
    auto gold_flow = gold->minCostFlowGold();
    EXPECT_EQ(max_flow, gold_flow);
}
