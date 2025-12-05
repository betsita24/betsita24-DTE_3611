#include <lib3611/w2_subset_sum/subset_sum.h>
#include <benchmark/benchmark.h>

namespace alg = dte3611::np::algorithms;

// Generic benchmark function
static void BM_SubsetSum_Template(benchmark::State& state,
                                  const std::vector<int>& data,
                                  int target)
{
    for (auto _ : state) {
        auto result = alg::subset_sum(data, target);
        benchmark::DoNotOptimize(result);
    }
}

// Function to register all benchmarks
void registerSubsetSumBenchmarks() {
    BENCHMARK_CAPTURE(BM_SubsetSum_Template, P06_n6,
                      std::vector<int>{1, 2, 4, 8, 16, 32}, 22);

    BENCHMARK_CAPTURE(BM_SubsetSum_Template, P01_n8,
                      std::vector<int>{15, 22, 14, 26, 32, 9, 16, 8}, 53);

    BENCHMARK_CAPTURE(BM_SubsetSum_Template, P04_n10,
                      std::vector<int>{41, 34, 21, 20, 8, 7, 7, 4, 3, 3}, 50);

    BENCHMARK_CAPTURE(BM_SubsetSum_Template, P07_n10,
                      std::vector<int>{25, 27, 3, 12, 6, 15, 9, 30, 21, 19}, 50);

    BENCHMARK_CAPTURE(BM_SubsetSum_Template, P05_n9,
                      std::vector<int>{81, 80, 43, 40, 30, 26, 12, 11, 9}, 100);

    BENCHMARK_CAPTURE(BM_SubsetSum_Template, P02_n10,
                      std::vector<int>{267, 493, 869, 961, 1000, 1153, 1246, 1598, 1766, 1922}, 5842);

    BENCHMARK_CAPTURE(BM_SubsetSum_Template, P03_n21,
                      std::vector<int>{
                          518533, 1037066, 2074132, 1648264, 796528, 1593056, 686112,
                          1372224, 244448, 488896, 977792, 1955584, 1411168, 322336,
                          644672, 1289344, 78688, 157376, 314752, 629504, 1259008
                      }, 2463098);
}

int main(int argc, char** argv) {
    ::benchmark::Initialize(&argc, argv);

    // Register all benchmarks at runtime (no non-POD static globals)
    registerSubsetSumBenchmarks();

    ::benchmark::RunSpecifiedBenchmarks();
}
