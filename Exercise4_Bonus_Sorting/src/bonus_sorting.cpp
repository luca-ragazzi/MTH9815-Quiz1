// bonus_sorting.cpp: Tim sort, shell sort and bucket sort (Exercise 4).

#include "bonus_sorting.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace dsa {

namespace {

constexpr std::size_t kMinMerge = 64;

struct Run {
    std::size_t start;
    std::size_t length;
};

// Sorts values[low, high), given that values[low, sorted_end) is already sorted. Inserting
// after equal elements (upper bound) keeps the sort stable.
void BinaryInsertionSort(std::vector<int>& values, std::size_t low, std::size_t high,
                         std::size_t sorted_end) {
    for (std::size_t i = sorted_end; i < high; ++i) {
        const int value = values[i];
        std::size_t left = low;
        std::size_t right = i;
        while (left < right) {
            const std::size_t mid = left + (right - left) / 2;
            if (value < values[mid]) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }
        for (std::size_t j = i; j > left; --j) {
            values[j] = values[j - 1];
        }
        values[left] = value;
    }
}

void ReverseRange(std::vector<int>& values, std::size_t low, std::size_t high) {
    while (low + 1 < high) {
        --high;
        std::swap(values[low], values[high]);
        ++low;
    }
}

// Returns the length of the natural run starting at `low`. A strictly descending run is
// reversed in place (strictness keeps equal elements in order, i.e. stability).
std::size_t CountRunAndMakeAscending(std::vector<int>& values, std::size_t low,
                                     std::size_t high) {
    std::size_t run_end = low + 1;
    if (run_end == high) {
        return 1;
    }
    if (values[run_end] < values[low]) {
        while (run_end < high && values[run_end] < values[run_end - 1]) {
            ++run_end;
        }
        ReverseRange(values, low, run_end);
    } else {
        while (run_end < high && !(values[run_end] < values[run_end - 1])) {
            ++run_end;
        }
    }
    return run_end - low;
}

// First index in [low, high) whose element is greater than key.
std::size_t UpperBound(const std::vector<int>& values, std::size_t low, std::size_t high,
                       int key) {
    while (low < high) {
        const std::size_t mid = low + (high - low) / 2;
        if (key < values[mid]) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }
    return low;
}

// First index in [low, high) whose element is not less than key.
std::size_t LowerBound(const std::vector<int>& values, std::size_t low, std::size_t high,
                       int key) {
    while (low < high) {
        const std::size_t mid = low + (high - low) / 2;
        if (values[mid] < key) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low;
}

class TimSorter {
public:
    explicit TimSorter(std::vector<int>& values) : values_(values) {}

    void Sort() {
        const std::size_t n = values_.size();
        const std::size_t min_run = detail::ComputeMinRun(n);
        std::size_t low = 0;
        while (low < n) {
            std::size_t run_length = CountRunAndMakeAscending(values_, low, n);
            if (run_length < min_run) {
                const std::size_t forced = std::min(min_run, n - low);
                BinaryInsertionSort(values_, low, low + forced, low + run_length);
                run_length = forced;
            }
            runs_.push_back(Run{low, run_length});
            MergeCollapse();
            low += run_length;
        }
        MergeForceCollapse();
    }

private:
    // Restores len[i-2] > len[i-1] + len[i] and len[i-1] > len[i] on the run stack,
    // checking four runs (the de Gouw et al. 2015 fix).
    void MergeCollapse() {
        while (runs_.size() > 1) {
            std::size_t n = runs_.size() - 2;
            if ((n > 0 && runs_[n - 1].length <= runs_[n].length + runs_[n + 1].length) ||
                (n > 1 && runs_[n - 2].length <= runs_[n - 1].length + runs_[n].length)) {
                if (runs_[n - 1].length < runs_[n + 1].length) {
                    --n;
                }
            } else if (runs_[n].length > runs_[n + 1].length) {
                break;
            }
            MergeAt(n);
        }
    }

    void MergeForceCollapse() {
        while (runs_.size() > 1) {
            std::size_t n = runs_.size() - 2;
            if (n > 0 && runs_[n - 1].length < runs_[n + 1].length) {
                --n;
            }
            MergeAt(n);
        }
    }

    // Merges runs i and i + 1 (adjacent in the array).
    void MergeAt(std::size_t index) {
        Run& first = runs_[index];
        const Run& second = runs_[index + 1];
        MergeAdjacent(first.start, first.length, second.length);
        first.length += second.length;
        runs_.erase(runs_.begin() + static_cast<std::ptrdiff_t>(index) + 1);
    }

    void MergeAdjacent(std::size_t base1, std::size_t length1, std::size_t length2) {
        const std::size_t base2 = base1 + length1;
        // Elements of run 1 that are <= run 2's first element are already in place.
        const std::size_t skip = UpperBound(values_, base1, base2, values_[base2]) - base1;
        base1 += skip;
        length1 -= skip;
        if (length1 == 0) {
            return;
        }
        // Elements of run 2 that are >= run 1's last element are already in place.
        length2 = LowerBound(values_, base2, base2 + length2, values_[base2 - 1]) - base2;
        if (length2 == 0) {
            return;
        }
        buffer_.clear();
        for (std::size_t i = 0; i < length1; ++i) {
            buffer_.push_back(values_[base1 + i]);
        }
        std::size_t left = 0;
        std::size_t right = base2;
        const std::size_t right_end = base2 + length2;
        std::size_t out = base1;
        while (left < length1 && right < right_end) {
            if (values_[right] < buffer_[left]) {
                values_[out++] = values_[right++];
            } else {
                values_[out++] = buffer_[left++];  // ties favour run 1: stable
            }
        }
        while (left < length1) {
            values_[out++] = buffer_[left++];
        }
    }

    std::vector<int>& values_;
    std::vector<int> buffer_;
    std::vector<Run> runs_;
};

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

}  // namespace

namespace detail {

std::size_t ComputeMinRun(std::size_t n) {
    std::size_t remainder_bit = 0;
    while (n >= kMinMerge) {
        remainder_bit |= n & 1u;
        n >>= 1;
    }
    return n + remainder_bit;
}

}  // namespace detail

void TimSort(std::vector<int>& values) {
    if (values.size() < 2) {
        return;
    }
    TimSorter(values).Sort();
}

void ShellSort(std::vector<int>& values) {
    const std::size_t n = values.size();
    std::size_t gap = 1;
    while (gap < n / 3) {
        gap = 3 * gap + 1;  // 1, 4, 13, 40, 121, ...
    }
    for (; gap > 0; gap /= 3) {
        for (std::size_t i = gap; i < n; ++i) {
            const int value = values[i];
            std::size_t j = i;
            while (j >= gap && value < values[j - gap]) {
                values[j] = values[j - gap];
                j -= gap;
            }
            values[j] = value;
        }
    }
}

void BucketSort(std::vector<int>& values) {
    const std::size_t n = values.size();
    if (n < 2) {
        return;
    }
    const auto [min_it, max_it] = std::minmax_element(values.begin(), values.end());
    const std::int64_t min_value = *min_it;
    const std::int64_t range = static_cast<std::int64_t>(*max_it) - min_value;  // no overflow
    if (range == 0) {
        return;  // all equal
    }
    // width > range / n, so (value - min) / width <= range / width < n: index always valid.
    const std::int64_t width = range / static_cast<std::int64_t>(n) + 1;
    std::vector<std::vector<int>> buckets(n);
    for (const int value : values) {
        buckets[static_cast<std::size_t>((value - min_value) / width)].push_back(value);
    }
    std::size_t out = 0;
    for (std::vector<int>& bucket : buckets) {
        InsertionSort(bucket);
        for (const int value : bucket) {
            values[out++] = value;
        }
    }
}

}  // namespace dsa
