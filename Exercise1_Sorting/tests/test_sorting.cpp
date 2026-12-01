// test_sorting.cpp: unit tests for the six sorting algorithms (Exercise 1).
// Generated from docs/testing_guide.md.

#include "sorting.h"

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
        {"BubbleSort", dsa::BubbleSort}, {"InsertionSort", dsa::InsertionSort},
        {"SelectionSort", dsa::SelectionSort}, {"MergeSort", dsa::MergeSort},
        {"HeapSort", dsa::HeapSort}, {"QuickSort", dsa::QuickSort},
    };
    return algorithms;
}

const std::vector<Algorithm>& FastAlgorithms() {
    static const std::vector<Algorithm> algorithms = {
        {"MergeSort", dsa::MergeSort}, {"HeapSort", dsa::HeapSort},
        {"QuickSort", dsa::QuickSort},
    };
    return algorithms;
}

// Sorts a copy of `input` with each algorithm and compares with std::sort (the oracle).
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

TEST(AlreadySorted) { ExpectAllSortCorrectly(Ascending(200)); }

TEST(ReverseSorted) {
    std::vector<int> values = Ascending(200);
    std::reverse(values.begin(), values.end());
    ExpectAllSortCorrectly(values);
}

TEST(AllEqual) { ExpectAllSortCorrectly(std::vector<int>(200, 7)); }

TEST(ManyDuplicates) { ExpectAllSortCorrectly(RandomValues(500, 0, 5, 11)); }

TEST(NegativeAndPositiveValues) { ExpectAllSortCorrectly(RandomValues(500, -1000, 1000, 12)); }

TEST(ExtremeValues) {
    ExpectAllSortCorrectly({INT_MAX, INT_MIN, 0, -1, 1, INT_MAX, INT_MIN, 0});
}

TEST(OrganPipe) {
    std::vector<int> values = Ascending(100);
    std::vector<int> descending = values;
    std::reverse(descending.begin(), descending.end());
    values.insert(values.end(), descending.begin(), descending.end());
    ExpectAllSortCorrectly(values);
}

TEST(SawTooth) {
    std::vector<int> values(300);
    for (std::size_t i = 0; i < values.size(); ++i) {
        values[i] = static_cast<int>(i % 10);
    }
    ExpectAllSortCorrectly(values);
}

TEST(EverySmallSizeRandomized) {
    for (std::size_t size = 0; size <= 64; ++size) {
        for (unsigned seed = 1; seed <= 5; ++seed) {
            ExpectAllSortCorrectly(RandomValues(size, -20, 20, seed * 100 + 3));
        }
    }
}

TEST(LargeRandomArray) { ExpectAllSortCorrectly(RandomValues(3000, INT_MIN, INT_MAX, 99)); }

TEST(LargeInputsForFastAlgorithms) {
    constexpr std::size_t kSize = 200000;
    ExpectAllSortCorrectly(RandomValues(kSize, INT_MIN, INT_MAX, 2026), FastAlgorithms());
    std::vector<int> sorted = Ascending(kSize);
    ExpectAllSortCorrectly(sorted, FastAlgorithms());
    std::reverse(sorted.begin(), sorted.end());
    ExpectAllSortCorrectly(sorted, FastAlgorithms());
    ExpectAllSortCorrectly(std::vector<int>(kSize, 5), FastAlgorithms());
}

int main() { return mini_test::RunAllTests(); }
