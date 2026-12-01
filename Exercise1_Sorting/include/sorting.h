// sorting.h: six classic sorting algorithms for arrays of integers (Exercise 1).
//
// Every function sorts `values` in place into ascending (non-decreasing) order.
// n = values.size().

#ifndef DSA_SORTING_H
#define DSA_SORTING_H

#include <vector>

namespace dsa {

// Repeatedly swaps adjacent out-of-order pairs; stops after a pass with no swaps.
// Time O(n^2) average/worst, O(n) best (sorted input). Space O(1). Stable.
void BubbleSort(std::vector<int>& values);

// Grows a sorted prefix, shifting larger elements right to insert each new one.
// Time O(n^2) average/worst, O(n) best. Space O(1). Stable.
void InsertionSort(std::vector<int>& values);

// Repeatedly selects the minimum of the unsorted suffix and swaps it into place.
// Time O(n^2) in every case. Space O(1). At most n - 1 swaps. Not stable.
void SelectionSort(std::vector<int>& values);

// Top-down merge sort with one auxiliary buffer allocated once per call.
// Time O(n log n) average/worst, O(n) best (halves already in order). Space O(n). Stable.
// Throws std::bad_alloc only if the buffer cannot be allocated.
void MergeSort(std::vector<int>& values);

// In-place heap sort: bottom-up max-heap construction, then repeated extraction.
// Time O(n log n) in every case. Space O(1). Not stable.
void HeapSort(std::vector<int>& values);

// Quick sort with median-of-three pivot and Hoare partitioning. Recurses into the
// smaller part and loops over the larger one, so stack depth is O(log n).
// Time O(n log n) average, O(n^2) worst (rare). Not stable.
void QuickSort(std::vector<int>& values);

}  // namespace dsa

#endif  // DSA_SORTING_H
