// test_max_heap.cpp: unit tests for the node-based MaxHeap with Add() (Exercise 2).
// Generated from docs/testing_guide.md.

#include "max_heap.h"

#include <algorithm>
#include <climits>
#include <cstddef>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "mini_test.h"

namespace {

dsa::MaxHeap<int> Build(const std::vector<int>& values) {
    dsa::MaxHeap<int> heap;
    for (int value : values) {
        heap.Add(value);
    }
    return heap;
}

std::vector<int> Sorted(std::vector<int> values) {
    std::sort(values.begin(), values.end());
    return values;
}

}  // namespace

TEST(NewHeapIsEmpty) {
    const dsa::MaxHeap<int> heap;
    EXPECT_EQ(heap.Size(), 0u);
    EXPECT_TRUE(heap.IsEmpty());
    EXPECT_TRUE(heap.IsValid());
    EXPECT_TRUE(heap.ToVector().empty());
}

TEST(MaxOnEmptyHeapThrows) {
    const dsa::MaxHeap<int> heap;
    EXPECT_THROW(heap.Max(), std::out_of_range);
}

TEST(AddMatchesHandComputedLevelOrder) {
    const std::vector<int> input = {5, 3, 17, 10, 84, 19, 6, 22, 9};
    const std::vector<std::vector<int>> expected = {
        {5}, {5, 3}, {17, 3, 5}, {17, 10, 5, 3}, {84, 17, 5, 3, 10},
        {84, 17, 19, 3, 10, 5}, {84, 17, 19, 3, 10, 5, 6},
        {84, 22, 19, 17, 10, 5, 6, 3}, {84, 22, 19, 17, 10, 5, 6, 3, 9},
    };
    dsa::MaxHeap<int> heap;
    for (std::size_t i = 0; i < input.size(); ++i) {
        heap.Add(input[i]);
        EXPECT_EQ(heap.ToVector(), expected[i]);
        EXPECT_TRUE(heap.IsValid());
    }
}

TEST(AddAscendingAndDescending) {
    dsa::MaxHeap<int> ascending;
    for (int value = 1; value <= 100; ++value) {
        ascending.Add(value);
        EXPECT_EQ(ascending.Max(), value);
        EXPECT_TRUE(ascending.IsValid());
    }
    const dsa::MaxHeap<int> descending = Build({9, 8, 7, 6, 5, 4, 3});
    EXPECT_EQ(descending.ToVector(), (std::vector<int>{9, 8, 7, 6, 5, 4, 3}));
}

TEST(AddDuplicatesAndExtremes) {
    const std::vector<int> input = {7, 7, INT_MIN, INT_MAX, 0, -1, 7, INT_MAX};
    const dsa::MaxHeap<int> heap = Build(input);
    EXPECT_TRUE(heap.IsValid());
    EXPECT_EQ(heap.Max(), INT_MAX);
    EXPECT_EQ(Sorted(heap.ToVector()), Sorted(input));
}

TEST(InvariantsHoldAfterEveryRandomAdd) {
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> distribution(-1000, 1000);
    dsa::MaxHeap<int> heap;
    std::vector<int> added;
    int running_max = INT_MIN;
    for (int i = 0; i < 2000; ++i) {
        const int value = distribution(generator);
        heap.Add(value);
        added.push_back(value);
        running_max = std::max(running_max, value);
        EXPECT_TRUE(heap.IsValid());
        EXPECT_EQ(heap.Max(), running_max);
        EXPECT_EQ(heap.Size(), added.size());
    }
    EXPECT_EQ(Sorted(heap.ToVector()), Sorted(added));
}

TEST(LargeHeap) {
    dsa::MaxHeap<int> heap;
    for (int i = 0; i < 100000; ++i) {
        heap.Add((i * 7919) % 100003);
    }
    EXPECT_EQ(heap.Size(), 100000u);
    EXPECT_TRUE(heap.IsValid());
}

TEST(WorksWithOtherTypes) {
    dsa::MaxHeap<std::string> words;
    for (const char* word : {"pear", "apple", "zebra", "mango"}) {
        words.Add(word);
    }
    EXPECT_EQ(words.Max(), std::string("zebra"));
    EXPECT_TRUE(words.IsValid());
    dsa::MaxHeap<double> numbers;
    numbers.Add(1.5);
    numbers.Add(-2.25);
    numbers.Add(3.75);
    EXPECT_EQ(numbers.Max(), 3.75);
}

TEST(CopyIsDeepAndIndependent) {
    dsa::MaxHeap<int> original = Build({10, 20, 30});
    dsa::MaxHeap<int> copy(original);
    copy.Add(99);
    EXPECT_EQ(original.Size(), 3u);
    EXPECT_EQ(original.Max(), 30);
    EXPECT_EQ(copy.Max(), 99);
    EXPECT_TRUE(copy.IsValid());
    dsa::MaxHeap<int> assigned;
    assigned = original;
    const dsa::MaxHeap<int>& alias = assigned;
    assigned = alias;  // self-assignment
    EXPECT_EQ(assigned.ToVector(), original.ToVector());
    EXPECT_TRUE(assigned.IsValid());
}

TEST(MoveLeavesSourceEmpty) {
    dsa::MaxHeap<int> source = Build({4, 8, 15, 16, 23, 42});
    dsa::MaxHeap<int> moved(std::move(source));
    EXPECT_EQ(moved.Size(), 6u);
    EXPECT_EQ(source.Size(), 0u);  // NOLINT: moved-from state is documented as empty
    EXPECT_TRUE(source.IsValid());
    source.Add(1);  // moved-from heap is still usable
    EXPECT_EQ(source.Max(), 1);
    dsa::MaxHeap<int> target;
    target = std::move(moved);
    EXPECT_EQ(target.Max(), 42);
    EXPECT_TRUE(moved.IsEmpty());
}

TEST(PrintTreeDrawsSideways) {
    const dsa::MaxHeap<int> heap = Build({3, 1, 2});
    std::ostringstream out;
    heap.PrintTree(out);
    EXPECT_EQ(out.str(), std::string("    2\n3\n    1\n"));
}

int main() { return mini_test::RunAllTests(); }
