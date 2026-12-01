// main.cpp: command-line demo for the max-heap (Exercise 2). See docs/running.md.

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
// heap after each Add() and draws the final tree.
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

    std::cout << "\nsize = " << heap.Size() << ", valid = " << (heap.IsValid() ? "yes" : "no")
              << "\n";
    return 0;
}
