// bonus_sorting.h: Tim sort, shell sort and bucket sort for arrays of integers
// (Exercise 4). Every function sorts `values` in place into ascending order.
// n = values.size(). Full complexity reasoning: docs/complexity.md.

#ifndef DSA_BONUS_SORTING_H
#define DSA_BONUS_SORTING_H

#include <cstddef>
#include <vector>

namespace dsa {

// Tim sort (after CPython's listsort, without galloping mode): natural runs extended to
// minrun with binary insertion sort, merged under the run-stack invariants.
// Time O(n) best (already sorted or reversed), O(n log n) average and worst.
// Extra space O(n). Stable.
void TimSort(std::vector<int>& values);

// Shell sort with Knuth's gaps 1, 4, 13, 40, ... (h = 3h + 1).
// Time O(n log n) best, about O(n^1.25) average (empirical), O(n^1.5) worst.
// Extra space O(1). Not stable.
void ShellSort(std::vector<int>& values);

// Bucket sort with n equal-width buckets over [min, max] and insertion sort per bucket.
// Time O(n + k) best and average (evenly spread values), O(n^2) worst (all values in one
// bucket). Extra space O(n + k), k = n buckets. Stable.
void BucketSort(std::vector<int>& values);

namespace detail {
// Tim sort's minimum run length for n elements: n itself if n < 64, otherwise a value in
// [32, 64] such that n / minrun is a power of two or slightly less. Exposed for tests.
std::size_t ComputeMinRun(std::size_t n);
}  // namespace detail

}  // namespace dsa

#endif  // DSA_BONUS_SORTING_H
