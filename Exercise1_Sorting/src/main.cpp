// main.cpp: command-line demo for the sorting algorithms (Exercise 1). See docs/running.md.

#include <charconv>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <string>
#include <system_error>
#include <vector>

#include "sorting.h"

namespace {

struct Algorithm {
    const char* key;
    const char* name;
    void (*sort)(std::vector<int>&);
};

const std::vector<Algorithm>& Algorithms() {
    static const std::vector<Algorithm> algorithms = {
        {"bubble", "BubbleSort", dsa::BubbleSort},
        {"insertion", "InsertionSort", dsa::InsertionSort},
        {"selection", "SelectionSort", dsa::SelectionSort},
        {"merge", "MergeSort", dsa::MergeSort},
        {"heap", "HeapSort", dsa::HeapSort},
        {"quick", "QuickSort", dsa::QuickSort},
    };
    return algorithms;
}

void PrintUsage(std::ostream& out) {
    out << "Usage:\n"
           "  sort_demo                           sort a sample array with every algorithm\n"
           "  sort_demo <algorithm> <n1> <n2> ... sort the given integers\n"
           "Algorithms: bubble, insertion, selection, merge, heap, quick, all\n";
}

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

void RunSorts(const std::vector<Algorithm>& selected, const std::vector<int>& input) {
    std::cout << std::left << std::setw(15) << "Input" << Format(input) << "\n";
    for (const Algorithm& algorithm : selected) {
        std::vector<int> values = input;
        algorithm.sort(values);
        std::cout << std::left << std::setw(15) << algorithm.name << Format(values) << "\n";
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::vector<std::string> args(argv + 1, argv + argc);
    if (args.empty()) {
        RunSorts(Algorithms(), {38, 27, 43, 3, 9, 82, 10, -5, 27, 0});
        return 0;
    }
    if (args[0] == "-h" || args[0] == "--help") {
        PrintUsage(std::cout);
        return 0;
    }
    std::vector<Algorithm> selected;
    for (const Algorithm& algorithm : Algorithms()) {
        if (args[0] == "all" || args[0] == algorithm.key) {
            selected.push_back(algorithm);
        }
    }
    if (selected.empty()) {
        std::cerr << "error: unknown algorithm '" << args[0] << "'\n";
        PrintUsage(std::cerr);
        return 1;
    }
    std::vector<int> input;
    for (std::size_t i = 1; i < args.size(); ++i) {
        int value = 0;
        if (!ParseInt(args[i], value)) {
            std::cerr << "error: '" << args[i] << "' is not an integer in the int range\n";
            return 1;
        }
        input.push_back(value);
    }
    RunSorts(selected, input);
    return 0;
}
