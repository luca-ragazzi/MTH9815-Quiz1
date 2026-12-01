// test_bonus_sorting.cpp: unit tests for Tim sort, shell sort and bucket sort (Exercise 4).
// Generated from docs/testing_guide.md.

#include "bonus_sorting.h"

#include <algorithm>
#include <climits>
#include <cstddef>
#include <numeric>
#include <random>
#include <vector>

#include "mini_test.h"

namespace {

struct Algorithm {
    const char* name;
    void (*sort)(std::vector<int>&);
};

const std::vector<Algorithm>& AllAlgorithms() {
    static const std::vector<Algorithm> algorithms = {
        {"TimSort", dsa::TimSort}, {"ShellSort", dsa::ShellSort},
        {"BucketSort", dsa::BucketSort},
    };
    return algorithms;
}

void ExpectAllSortCorrectly(const std::vector<int>& input,
                            const std::vector<Algorithm>& algorithms = AllAlgorithms()) {
    std::vector<int> expected = input;
    std::sort(expected.begin(), expected.end());
    for (const Algorithm& algorithm : algorithms) {
        std::vector<int> actual = input;
        algorithm.sort(actual);
        EXPECT_EQ_MSG(actual, expected, algorithm.name);
    }
}

void ExpectTimSortCorrect(const std::vector<int>& input) {
    ExpectAllSortCorrectly(input, {{"TimSort", dsa::TimSort}});
}

std::vector<int> RandomValues(std::size_t count, int min_value, int max_value, unsigned seed) {
    std::mt19937 generator(seed);
    std::uniform_int_distribution<int> distribution(min_value, max_value);
    std::vector<int> values(count);
    for (int& value : values) {
        value = distribution(generator);
    }
    return values;
}

std::vector<int> Ascending(std::size_t count) {
    std::vector<int> values(count);
    std::iota(values.begin(), values.end(), 1);
    return values;
}

}  // namespace

TEST(EmptyArray) { ExpectAllSortCorrectly({}); }

TEST(SingleElement) { ExpectAllSortCorrectly({42}); }

TEST(TwoElements) {
    ExpectAllSortCorrectly({2, 1});
    ExpectAllSortCorrectly({1, 2});
    ExpectAllSortCorrectly({7, 7});
}

TEST(KnownExample) {
    const std::vector<int> expected = {-3, 0, 1, 2, 5, 5, 6, 9};
    for (const Algorithm& algorithm : AllAlgorithms()) {
        std::vector<int> values = {5, 2, 9, 1, 5, 6, -3, 0};
        algorithm.sort(values);
        EXPECT_EQ_MSG(values, expected, algorithm.name);
    }
}

TEST(SortsInPlace) {
    for (const Algorithm& algorithm : AllAlgorithms()) {
        std::vector<int> values = RandomValues(100, -50, 50, 7);
        const int* storage = values.data();
        algorithm.sort(values);
        EXPECT_TRUE(values.data() == storage);
    }
}

TEST(AlreadySortedReverseSortedAllEqual) {
    std::vector<int> values = Ascending(300);
    ExpectAllSortCorrectly(values);
    std::reverse(values.begin(), values.end());
    ExpectAllSortCorrectly(values);
    ExpectAllSortCorrectly(std::vector<int>(300, 7));
}

TEST(ManyDuplicates) { ExpectAllSortCorrectly(RandomValues(500, 0, 5, 11)); }

TEST(NegativeAndPositiveValues) { ExpectAllSortCorrectly(RandomValues(500, -1000, 1000, 12)); }

TEST(ExtremeValues) {
    ExpectAllSortCorrectly({INT_MAX, INT_MIN, 0, -1, 1, INT_MAX, INT_MIN, 0});
}

TEST(EverySmallSizeRandomized) {
    for (std::size_t size = 0; size <= 64; ++size) {
        for (unsigned seed = 1; seed <= 5; ++seed) {
            ExpectAllSortCorrectly(RandomValues(size, -20, 20, seed * 100 + 3));
        }
    }
}

TEST(LargeRandomArray) { ExpectAllSortCorrectly(RandomValues(3000, INT_MIN, INT_MAX, 99)); }

TEST(LargeInputs) {
    constexpr std::size_t kSize = 200000;
    ExpectAllSortCorrectly(RandomValues(kSize, INT_MIN, INT_MAX, 2026));
    std::vector<int> sorted = Ascending(kSize);
    ExpectAllSortCorrectly(sorted);
    std::reverse(sorted.begin(), sorted.end());
    ExpectAllSortCorrectly(sorted);
}

TEST(ComputeMinRunMatchesReference) {
    for (std::size_t n = 0; n < 64; ++n) {
        EXPECT_EQ(dsa::detail::ComputeMinRun(n), n);
    }
    EXPECT_EQ(dsa::detail::ComputeMinRun(64), 32u);
    EXPECT_EQ(dsa::detail::ComputeMinRun(65), 33u);
    EXPECT_EQ(dsa::detail::ComputeMinRun(127), 64u);
    EXPECT_EQ(dsa::detail::ComputeMinRun(128), 32u);
    EXPECT_EQ(dsa::detail::ComputeMinRun(1000), 63u);
    for (std::size_t n = 64; n <= 100000; ++n) {
        const std::size_t min_run = dsa::detail::ComputeMinRun(n);
        EXPECT_TRUE(min_run >= 32 && min_run <= 64);
    }
}

TEST(TimSortNaturalRuns) {
    std::mt19937 generator(5);
    std::uniform_int_distribution<int> length_distribution(1, 300);
    std::vector<int> runs;
    for (int run = 0; run < 40; ++run) {
        std::vector<int> chunk = RandomValues(static_cast<std::size_t>(length_distribution(generator)),
                                              -1000, 1000, static_cast<unsigned>(run));
        std::sort(chunk.begin(), chunk.end());
        if (run % 3 == 1) {
            std::reverse(chunk.begin(), chunk.end());
        }
        runs.insert(runs.end(), chunk.begin(), chunk.end());
    }
    ExpectTimSortCorrect(runs);
    std::vector<int> almost_sorted = Ascending(5000);
    std::swap(almost_sorted[10], almost_sorted[4000]);
    std::swap(almost_sorted[2500], almost_sorted[2501]);
    ExpectTimSortCorrect(almost_sorted);
}

TEST(TimSortSizesAroundMinRunBoundaries) {
    for (std::size_t size : {63u, 64u, 65u, 127u, 128u, 129u, 1000u, 4097u}) {
        ExpectTimSortCorrect(RandomValues(size, -100, 100, static_cast<unsigned>(size)));
    }
}

TEST(TimSortNonStrictDescendingRuns) {
    std::vector<int> values;
    for (int value = 200; value > 0; --value) {
        values.push_back(value);
        values.push_back(value);
    }
    ExpectTimSortCorrect(values);
}

TEST(TimSortMergeStress) {
    std::mt19937 generator(77);
    std::vector<int> values;
    const std::vector<std::size_t> lengths = {5000, 64, 1, 2000, 120, 30000, 7, 900, 64, 61000};
    for (std::size_t length : lengths) {
        std::vector<int> chunk = RandomValues(length, INT_MIN, INT_MAX,
                                              static_cast<unsigned>(generator()));
        std::sort(chunk.begin(), chunk.end());
        values.insert(values.end(), chunk.begin(), chunk.end());
    }
    ExpectTimSortCorrect(values);
}

TEST(BucketSortFullIntRange) {
    std::vector<int> values = RandomValues(5000, INT_MIN, INT_MAX, 31);
    values.push_back(INT_MIN);
    values.push_back(INT_MAX);
    ExpectAllSortCorrectly(values, {{"BucketSort", dsa::BucketSort}});
}

TEST(BucketSortSkewedDistribution) {
    std::vector<int> values = RandomValues(2999, 0, 100, 32);
    values.push_back(INT_MAX);
    ExpectAllSortCorrectly(values, {{"BucketSort", dsa::BucketSort}});
}

TEST(BucketSortTwoDistinctExtremes) {
    std::vector<int> values;
    for (int i = 0; i < 500; ++i) {
        values.push_back(i % 2 == 0 ? INT_MAX : INT_MIN);
    }
    ExpectAllSortCorrectly(values, {{"BucketSort", dsa::BucketSort}});
}

int main() { return mini_test::RunAllTests(); }
