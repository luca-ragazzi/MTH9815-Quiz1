// test_max_heap.cpp: unit tests for MaxHeap with removal (Exercise 3).
// Generated from docs/testing_guide.md. Includes the Exercise 2 tests as regression.

#include "max_heap.h"

#include <algorithm>
#include <climits>
#include <cstddef>
#include <functional>
#include <random>
#include <set>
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

// ---- Exercise 2 regression tests (Add and observers) ----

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

// ---- Exercise 3: removal ----

TEST(RemoveMaxOnEmptyHeapThrows) {
    dsa::MaxHeap<int> heap;
    EXPECT_THROW(heap.RemoveMax(), std::out_of_range);
}

TEST(RemoveMaxFromSingleElementHeap) {
    dsa::MaxHeap<int> heap = Build({7});
    EXPECT_EQ(heap.RemoveMax(), 7);
    EXPECT_TRUE(heap.IsEmpty());
    EXPECT_TRUE(heap.IsValid());
}

TEST(RemoveMaxHandComputed) {
    dsa::MaxHeap<int> heap = Build({5, 3, 17, 10, 84, 19, 6, 22, 9});
    EXPECT_EQ(heap.RemoveMax(), 84);
    EXPECT_EQ(heap.ToVector(), (std::vector<int>{22, 17, 19, 9, 10, 5, 6, 3}));
    EXPECT_TRUE(heap.IsValid());
}

TEST(RemoveMaxReturnsDescendingOrder) {
    std::mt19937 generator(7);
    std::uniform_int_distribution<int> distribution(INT_MIN, INT_MAX);
    std::vector<int> input(2000);
    for (int& value : input) {
        value = distribution(generator);
    }
    dsa::MaxHeap<int> heap = Build(input);
    std::vector<int> popped;
    while (!heap.IsEmpty()) {
        popped.push_back(heap.RemoveMax());
        EXPECT_TRUE(heap.IsValid());
    }
    std::vector<int> expected = Sorted(input);
    std::reverse(expected.begin(), expected.end());
    EXPECT_EQ(popped, expected);
}

TEST(RemoveLastNode) {
    dsa::MaxHeap<int> heap = Build({100, 50, 90, 40, 45, 80, 85});
    EXPECT_TRUE(heap.Remove(85));
    EXPECT_EQ(heap.ToVector(), (std::vector<int>{100, 50, 90, 40, 45, 80}));
    EXPECT_TRUE(heap.IsValid());
}

TEST(RemoveLeafThatMustSiftUp) {
    dsa::MaxHeap<int> heap = Build({100, 50, 90, 40, 45, 80, 85});
    EXPECT_TRUE(heap.Remove(40));
    EXPECT_EQ(heap.ToVector(), (std::vector<int>{100, 85, 90, 50, 45, 80}));
    EXPECT_TRUE(heap.IsValid());
}

TEST(RemoveInternalNodeThatMustSiftDown) {
    dsa::MaxHeap<int> heap = Build({100, 90, 80, 70, 60, 50, 40});
    EXPECT_TRUE(heap.Remove(90));
    EXPECT_EQ(heap.ToVector(), (std::vector<int>{100, 70, 80, 40, 60, 50}));
    EXPECT_TRUE(heap.IsValid());
}

TEST(RemoveRootByValue) {
    dsa::MaxHeap<int> heap = Build({100, 90, 80, 70, 60, 50, 40});
    EXPECT_TRUE(heap.Remove(100));
    EXPECT_EQ(heap.ToVector(), (std::vector<int>{90, 70, 80, 40, 60, 50}));
    EXPECT_TRUE(heap.IsValid());
}

TEST(RemoveMissingValueReturnsFalse) {
    dsa::MaxHeap<int> heap = Build({100, 90, 80, 70, 60, 50, 40});
    const std::vector<int> before = heap.ToVector();
    EXPECT_FALSE(heap.Remove(1000));
    EXPECT_FALSE(heap.Remove(-5));
    EXPECT_FALSE(heap.Remove(65));
    EXPECT_EQ(heap.ToVector(), before);
    dsa::MaxHeap<int> empty;
    EXPECT_FALSE(empty.Remove(1));
}

TEST(RemoveOneOfSeveralDuplicates) {
    dsa::MaxHeap<int> heap = Build({5, 5, 5, 1});
    EXPECT_TRUE(heap.Remove(5));
    EXPECT_EQ(heap.Size(), 3u);
    EXPECT_TRUE(heap.Contains(5));
    EXPECT_EQ(Sorted(heap.ToVector()), (std::vector<int>{1, 5, 5}));
    EXPECT_TRUE(heap.IsValid());
}

TEST(ContainsFindsEveryElement) {
    const std::vector<int> input = {12, 4, 25, 8, 33, 1, 19};
    const dsa::MaxHeap<int> heap = Build(input);
    for (int value : input) {
        EXPECT_TRUE(heap.Contains(value));
    }
    EXPECT_FALSE(heap.Contains(2));
    EXPECT_FALSE(heap.Contains(100));
}

TEST(RandomOperationsMatchMultisetModel) {
    std::mt19937 generator(2026);
    std::uniform_int_distribution<int> value_distribution(-50, 50);
    std::uniform_int_distribution<int> operation_distribution(0, 3);
    dsa::MaxHeap<int> heap;
    std::multiset<int> model;
    for (int step = 0; step < 5000; ++step) {
        const int value = value_distribution(generator);
        switch (operation_distribution(generator)) {
            case 0:
            case 1:
                heap.Add(value);
                model.insert(value);
                break;
            case 2: {
                const auto found = model.find(value);
                EXPECT_EQ(heap.Remove(value), found != model.end());
                if (found != model.end()) {
                    model.erase(found);
                }
                break;
            }
            default:
                if (!model.empty()) {
                    EXPECT_EQ(heap.RemoveMax(), *model.rbegin());
                    model.erase(std::prev(model.end()));
                }
                break;
        }
        EXPECT_EQ(heap.Size(), model.size());
        EXPECT_TRUE(heap.IsValid());
    }
    EXPECT_EQ(Sorted(heap.ToVector()), std::vector<int>(model.begin(), model.end()));
}

TEST(RemoveUntilEmptyThenReuse) {
    dsa::MaxHeap<int> heap = Build({3, 1, 2});
    EXPECT_TRUE(heap.Remove(1));
    EXPECT_TRUE(heap.Remove(3));
    EXPECT_TRUE(heap.Remove(2));
    EXPECT_TRUE(heap.IsEmpty());
    heap.Add(10);
    heap.Add(20);
    EXPECT_EQ(heap.Max(), 20);
    EXPECT_TRUE(heap.IsValid());
}

TEST(CopyIsIndependentAfterRemove) {
    const dsa::MaxHeap<int> original = Build({10, 20, 30, 40});
    dsa::MaxHeap<int> copy(original);
    copy.RemoveMax();
    copy.Remove(10);
    EXPECT_EQ(original.Size(), 4u);
    EXPECT_EQ(original.Max(), 40);
    EXPECT_EQ(copy.Size(), 2u);
}

int main() { return mini_test::RunAllTests(); }
