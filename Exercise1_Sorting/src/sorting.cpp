// sorting.cpp: implementation of the six sorting algorithms (Exercise 1).

#include "sorting.h"

#include <cstddef>
#include <utility>
#include <vector>

namespace dsa {

namespace {

// Merges the sorted ranges [low, mid) and [mid, high) of `values` through `buffer`.
// On ties the left element is taken first, which keeps the sort stable.
void Merge(std::vector<int>& values, std::vector<int>& buffer, std::size_t low,
           std::size_t mid, std::size_t high) {
    std::size_t left = low;
    std::size_t right = mid;
    std::size_t out = low;
    while (left < mid && right < high) {
        if (values[right] < values[left]) {
            buffer[out++] = values[right++];
        } else {
            buffer[out++] = values[left++];
        }
    }
    while (left < mid) {
        buffer[out++] = values[left++];
    }
    while (right < high) {
        buffer[out++] = values[right++];
    }
    for (std::size_t i = low; i < high; ++i) {
        values[i] = buffer[i];
    }
}

// Sorts the half-open range [low, high).
void MergeSortRange(std::vector<int>& values, std::vector<int>& buffer, std::size_t low,
                    std::size_t high) {
    if (high - low < 2) {
        return;
    }
    const std::size_t mid = low + (high - low) / 2;
    MergeSortRange(values, buffer, low, mid);
    MergeSortRange(values, buffer, mid, high);
    if (!(values[mid] < values[mid - 1])) {
        return;  // Halves already in order: skipping the merge gives the O(n) best case.
    }
    Merge(values, buffer, low, mid, high);
}

// Moves values[root] down until the max-heap property holds within values[0, size).
void SiftDown(std::vector<int>& values, std::size_t root, std::size_t size) {
    while (true) {
        std::size_t largest = root;
        const std::size_t left = 2 * root + 1;
        const std::size_t right = left + 1;
        if (left < size && values[largest] < values[left]) {
            largest = left;
        }
        if (right < size && values[largest] < values[right]) {
            largest = right;
        }
        if (largest == root) {
            return;
        }
        std::swap(values[root], values[largest]);
        root = largest;
    }
}

// Hoare partition of the closed range [low, high], low < high. Returns j such that every
// element of [low, j] is <= every element of [j + 1, high], with low <= j < high.
std::size_t Partition(std::vector<int>& values, std::size_t low, std::size_t high) {
    // Median of three: afterwards values[low] <= values[mid] <= values[high]. These act
    // as sentinels, so neither scan below can run outside [low, high].
    const std::size_t mid = low + (high - low) / 2;
    if (values[mid] < values[low]) {
        std::swap(values[mid], values[low]);
    }
    if (values[high] < values[low]) {
        std::swap(values[high], values[low]);
    }
    if (values[high] < values[mid]) {
        std::swap(values[high], values[mid]);
    }
    const int pivot = values[mid];
    std::size_t i = low;
    std::size_t j = high;
    while (true) {
        while (values[i] < pivot) {
            ++i;
        }
        while (pivot < values[j]) {
            --j;
        }
        if (i >= j) {
            return j;
        }
        std::swap(values[i], values[j]);
        ++i;
        --j;  // Safe: i < j before the decrement, so j stays >= low.
    }
}

// Sorts the closed range [low, high]. Recursing only into the smaller part bounds the
// stack depth by O(log n).
void QuickSortRange(std::vector<int>& values, std::size_t low, std::size_t high) {
    while (low < high) {
        const std::size_t split = Partition(values, low, high);
        if (split - low < high - split) {
            QuickSortRange(values, low, split);
            low = split + 1;
        } else {
            QuickSortRange(values, split + 1, high);
            high = split;
        }
    }
}

}  // namespace

void BubbleSort(std::vector<int>& values) {
    for (std::size_t end = values.size(); end > 1; --end) {
        bool swapped = false;
        for (std::size_t i = 1; i < end; ++i) {
            if (values[i] < values[i - 1]) {
                std::swap(values[i], values[i - 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            return;
        }
    }
}

void InsertionSort(std::vector<int>& values) {
    for (std::size_t i = 1; i < values.size(); ++i) {
        const int key = values[i];
        std::size_t j = i;
        while (j > 0 && key < values[j - 1]) {
            values[j] = values[j - 1];
            --j;
        }
        values[j] = key;
    }
}

void SelectionSort(std::vector<int>& values) {
    const std::size_t n = values.size();
    for (std::size_t i = 0; i + 1 < n; ++i) {
        std::size_t min_index = i;
        for (std::size_t j = i + 1; j < n; ++j) {
            if (values[j] < values[min_index]) {
                min_index = j;
            }
        }
        if (min_index != i) {
            std::swap(values[i], values[min_index]);
        }
    }
}

void MergeSort(std::vector<int>& values) {
    if (values.size() < 2) {
        return;
    }
    std::vector<int> buffer(values.size());
    MergeSortRange(values, buffer, 0, values.size());
}

void HeapSort(std::vector<int>& values) {
    const std::size_t n = values.size();
    if (n < 2) {
        return;
    }
    for (std::size_t i = n / 2; i-- > 0;) {
        SiftDown(values, i, n);
    }
    for (std::size_t end = n - 1; end > 0; --end) {
        std::swap(values[0], values[end]);
        SiftDown(values, 0, end);
    }
}

void QuickSort(std::vector<int>& values) {
    if (values.size() < 2) {
        return;
    }
    QuickSortRange(values, 0, values.size() - 1);
}

}  // namespace dsa
