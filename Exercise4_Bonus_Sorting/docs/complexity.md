# Complexity: Exercise 4, Tim Sort, Shell Sort and Bucket Sort

n = number of elements, k = number of buckets (bucket sort uses k = n).

| Algorithm | Best | Average | Worst | Extra space | Stable |
|---|---|---|---|---|---|
| Tim sort | O(n) | O(n log n) | O(n log n) | O(n) | Yes |
| Shell sort (Knuth gaps) | O(n log n) | about O(n^1.25), measured (no proof known) | O(n^1.5) | O(1) | No |
| Bucket sort | O(n + k) | O(n + k) for evenly spread values | O(n²) | O(n + k) | Yes |

## Tim sort

- **Best, O(n):** on input that is already sorted or strictly reversed, the whole array is
  one natural run. Finding it takes n − 1 comparisons (plus an O(n) reversal), and nothing
  needs merging.
- **Worst, O(n log n):** runs have at least `minrun` elements (32 to 64), so there are at
  most n / 32 runs. Insertion-sorting each short run costs O(minrun²) per run, which is
  O(n · minrun) = O(n) overall because minrun is a constant. The run-stack invariants
  (`len[i-2] > len[i-1] + len[i]` and `len[i-1] > len[i]`) make run lengths grow at least
  like the Fibonacci numbers. So the stack never holds more than O(log n) runs, each
  element takes part in O(log n) merges, and each merge is linear: O(n log n) in total.
  `minrun` is chosen so that n / minrun is a power of two or slightly less, which keeps the
  final merges balanced.
- **Space, O(n):** the merge buffer holds a copy of the left run (up to n elements). The
  run stack is O(log n).
- **Stable:** only strictly descending runs are reversed, binary insertion places each
  element after any equal ones, and merges take from the left run on ties.
- **Simplification:** there is no galloping mode. Instead, each merge first binary-searches
  for the elements already in place at both ends and skips them. This keeps the
  O(n log n) bound and the O(n) best case, but loses some of Timsort's speed-up on highly
  structured data.

## Shell sort (gaps 1, 4, 13, 40, …, h ← 3h + 1)

- **Worst, O(n^1.5):** for this gap sequence the worst case is Θ(n^(3/2)) (Pratt 1971;
  Knuth, *TAOCP* Vol. 3 §5.2.1).
- **Best, O(n log n):** on sorted input, each gap pass makes about n comparisons and no
  moves, and there are about log₃ n passes.
- **Average:** no exact analysis is known for this sequence. Experiments give about
  O(n^1.25).
- **Space, O(1):** it sorts in place.
- **Not stable:** long-distance moves can carry an element past an equal one.

## Bucket sort (k = n buckets of equal width over [min, max], insertion sort per bucket)

- **Average, O(n + k):** with evenly spread values, each bucket receives about one element.
  The expected value of Σ nᵢ² is below 2n, so insertion-sorting all the buckets costs O(n).
  Distributing the values and concatenating the buckets cost O(n + k).
- **Best, O(n + k):** every bucket holds at most one element. When all values are equal
  the function returns right after the O(n) min/max scan.
- **Worst, O(n²):** almost every value lands in one bucket, for example 2,999 values in
  [0, 100] plus a single `INT_MAX`. That bucket's insertion sort is then quadratic. The test
  `BucketSortSkewedDistribution` covers this input.
- **Space, O(n + k):** the buckets hold copies of all n values, plus k bucket headers.
- **Stable:** values go into buckets in input order, insertion sort is stable, and the
  buckets are concatenated in order.
- **Overflow safety:** `max − min` can reach 2³² − 1, so the range and the bucket index are
  computed in `std::int64_t`. Because width = range / n + 1 > range / n, every index is
  below n.
- Distributing values into buckets uses arithmetic, not comparisons, so the Ω(n log n)
  lower bound for comparison sorts does not apply to the average case.
