#include <lib3611/w2_knapsack/knapsack.h>
#include <benchmark/benchmark.h>
#include <vector>
#include <utility>

namespace alg = dte3611::np::algorithms;

// Helper to convert vector<pair> to format your algorithm expects
static void BM_Knapsack_Template(benchmark::State& state,
                                 const std::vector<std::pair<int, int>>& items,
                                 int capacity)
{
    // Prepare input in format your algorithm expects
    struct Item {
        int weight;
        int value;
    };

    std::vector<Item> item_objects;
    for (const auto& [w, v] : items) {
        item_objects.push_back({w, v});
    }

    // Output buffer for selected items
    std::vector<bool> selected(items.size(), false);

    for (auto _ : state) {
        // Call your actual knapsack algorithm
        int max_value = alg::knapsack_01(
            item_objects.begin(),
            item_objects.end(),
            selected.begin(),
            capacity,
            [](const Item& item) { return item.value; },  // value projection
            [](const Item& item) { return item.weight; }  // weight projection
            );

        benchmark::DoNotOptimize(max_value);
        benchmark::DoNotOptimize(selected);
    }
}

// Register all benchmarks
void registerKnapsackBenchmarks() {
    // P02: n=5, capacity=26 (smallest)
    BENCHMARK_CAPTURE(BM_Knapsack_Template, P02_n5_cap26,
                      std::vector<std::pair<int, int>>{
                          {12, 24},
                          {7, 13},
                          {11, 23},
                          {8, 15},
                          {9, 16}
                      }, 26);

    // P04: n=7, capacity=50
    BENCHMARK_CAPTURE(BM_Knapsack_Template, P04_n7_cap50,
                      std::vector<std::pair<int, int>>{
                          {31, 70},
                          {10, 20},
                          {20, 39},
                          {19, 37},
                          {4, 7},
                          {3, 5},
                          {6, 10}
                      }, 50);

    // P05: n=8, capacity=104
    BENCHMARK_CAPTURE(BM_Knapsack_Template, P05_n8_cap104,
                      std::vector<std::pair<int, int>>{
                          {25, 350},
                          {35, 400},
                          {45, 450},
                          {5, 20},
                          {25, 70},
                          {3, 8},
                          {2, 5},
                          {2, 5}
                      }, 104);

    // P03: n=6, capacity=190
    BENCHMARK_CAPTURE(BM_Knapsack_Template, P03_n6_cap190,
                      std::vector<std::pair<int, int>>{
                          {56, 50},
                          {59, 50},
                          {80, 64},
                          {64, 46},
                          {75, 50},
                          {17, 5}
                      }, 190);

    // P01: n=10, capacity=165 (classic)
    BENCHMARK_CAPTURE(BM_Knapsack_Template, P01_n10_cap165,
                      std::vector<std::pair<int, int>>{
                          {23, 92},
                          {31, 57},
                          {29, 49},
                          {44, 68},
                          {53, 60},
                          {38, 43},
                          {63, 67},
                          {85, 84},
                          {89, 87},
                          {82, 72}
                      }, 165);

    // P06: n=7, capacity=170
    BENCHMARK_CAPTURE(BM_Knapsack_Template, P06_n7_cap170,
                      std::vector<std::pair<int, int>>{
                          {41, 442},
                          {50, 525},
                          {49, 511},
                          {59, 593},
                          {55, 546},
                          {57, 564},
                          {60, 617}
                      }, 170);

    // P07: n=15, capacity=750
    BENCHMARK_CAPTURE(BM_Knapsack_Template, P07_n15_cap750,
                      std::vector<std::pair<int, int>>{
                          {70, 135}, {73, 139}, {77, 149}, {80, 150},
                          {82, 156}, {87, 163}, {90, 173}, {94, 184},
                          {98, 192}, {106, 201}, {110, 210}, {113, 214},
                          {115, 221}, {118, 229}, {120, 240}
                      }, 750);

    // P08: n=24, capacity=6404180 (largest - huge!)
    // WARNING: This will allocate HUGE memory: 24×6.4M = 153M cells!
    BENCHMARK_CAPTURE(BM_Knapsack_Template, P08_n24_cap6404180,
                      std::vector<std::pair<int, int>>{
                          {382745, 825594}, {799601, 1677009}, {909247, 1676628},
                          {729069, 1523970}, {467902, 943972}, {44328, 97426},
                          {34610, 69666}, {698150, 1296457}, {823460, 1679693},
                          {903959, 1902996}, {853665, 1844992}, {551830, 1049289},
                          {610856, 1252836}, {670702, 1319836}, {488960, 953277},
                          {951111, 2067538}, {323046, 675367}, {446298, 853655},
                          {931161, 1826027}, {31385, 65731}, {496951, 901489},
                          {264724, 577243}, {224916, 466257}, {169684, 369261}
                      }, 6404180)->Iterations(1);  // Only 1 iteration for this huge one!
}

int main(int argc, char** argv) {
    ::benchmark::Initialize(&argc, argv);
    registerKnapsackBenchmarks();
    ::benchmark::RunSpecifiedBenchmarks();
    return 0;
}
