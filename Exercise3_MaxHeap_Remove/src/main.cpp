// main.cpp: command-line demo for the max-heap (Exercise 3). See docs/running.md.

#include <charconv>
#include <cstddef>
#include <iostream>
#include <string>
#include <system_error>
#include <vector>

#include "max_heap.h"

namespace {

std::string Format(const std::vector<int>& values) {
    std::string text = "[";
    for (std::size_t i = 0; i < values.size(); ++i) {
        text += (i == 0 ? "" : ", ") + std::to_string(values[i]);
    }
    return text + "]";
}

bool ParseInt(const std::string& text, int& value) {
    const char* begin = text.data();
    const char* end = begin + text.size();
    const auto [stop, error] = std::from_chars(begin, end, value);
    return error == std::errc() && stop == end;
}

}  // namespace

// Usage: heap_demo [n1 n2 ...]   adds the numbers (default sample if none), prints the
// heap, then demonstrates RemoveMax() and Remove(value).
int main(int argc, char* argv[]) {
    std::vector<int> input = {5, 3, 17, 10, 84, 19, 6, 22, 9};
    if (argc > 1) {
        input.clear();
        for (int i = 1; i < argc; ++i) {
            int value = 0;
            if (!ParseInt(argv[i], value)) {
                std::cerr << "error: '" << argv[i] << "' is not an integer\n"
                          << "usage: heap_demo [n1 n2 ...]\n";
                return 1;
            }
            input.push_back(value);
        }
    }

    dsa::MaxHeap<int> heap;
    for (int value : input) {
        heap.Add(value);
        std::cout << "add " << value << " -> " << Format(heap.ToVector()) << "\n";
    }
    std::cout << "\nTree (root on the left, right subtree above, left below):\n";
    heap.PrintTree(std::cout);

    if (!heap.IsEmpty()) {
        const int removed = heap.RemoveMax();
        std::cout << "\nRemoveMax() -> " << removed << "   heap: " << Format(heap.ToVector())
                  << "\n";
    }
    if (!heap.IsEmpty()) {
        const int target = heap.ToVector().back();
        const bool found = heap.Remove(target);
        std::cout << "Remove(" << target << ") -> " << (found ? "true" : "false")
                  << "   heap: " << Format(heap.ToVector()) << "\n";
    }
    const bool missing = heap.Remove(-12345);
    std::cout << "Remove(-12345) -> " << (missing ? "true" : "false") << "   heap unchanged\n";
    std::cout << "size = " << heap.Size() << ", valid = " << (heap.IsValid() ? "yes" : "no")
              << "\n";
    return 0;
}
