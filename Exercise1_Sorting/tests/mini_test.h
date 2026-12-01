// mini_test.h: a minimal, dependency-free unit-test harness (GoogleTest-like macros).
//
//   TEST(Name) { EXPECT_EQ(1 + 1, 2); }
//   int main() { return mini_test::RunAllTests(); }
//
// Failed expectations print file:line and the test keeps running. RunAllTests() returns
// 0 if every test passed and 1 otherwise, so `make test` fails when a test fails.

#ifndef DSA_MINI_TEST_H
#define DSA_MINI_TEST_H

#include <cstddef>
#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace mini_test {

using TestFunction = void (*)();

struct TestCase {
    const char* name;
    TestFunction function;
};

inline std::vector<TestCase>& Registry() {
    static std::vector<TestCase> registry;
    return registry;
}

inline int& CurrentFailures() {
    static int failures = 0;
    return failures;
}

class Registrar {
public:
    Registrar(const char* name, TestFunction function) {
        Registry().push_back(TestCase{name, function});
    }
};

template <typename T>
std::string Describe(const T& value) {
    std::ostringstream out;
    out << std::boolalpha << value;
    return out.str();
}

template <typename T>
std::string Describe(const std::vector<T>& values) {
    constexpr std::size_t kMaxShown = 20;
    std::ostringstream out;
    out << "{";
    for (std::size_t i = 0; i < values.size() && i < kMaxShown; ++i) {
        out << (i == 0 ? "" : ", ") << Describe(values[i]);
    }
    if (values.size() > kMaxShown) {
        out << ", ... (" << values.size() << " elements)";
    }
    out << "}";
    return out.str();
}

inline void ReportFailure(const char* file, int line, const std::string& message) {
    ++CurrentFailures();
    std::cout << "    " << file << ":" << line << ": " << message << "\n";
}

template <typename A, typename E>
void CheckEqual(const A& actual, const E& expected, const char* actual_text,
                const char* expected_text, const char* file, int line,
                const std::string& context) {
    if (actual == expected) {
        return;
    }
    std::ostringstream message;
    message << "EXPECT_EQ(" << actual_text << ", " << expected_text << ") failed";
    if (!context.empty()) {
        message << " [" << context << "]";
    }
    message << "\n      actual:   " << Describe(actual)
            << "\n      expected: " << Describe(expected);
    ReportFailure(file, line, message.str());
}

inline int RunAllTests() {
    int failed_tests = 0;
    for (const TestCase& test : Registry()) {
        CurrentFailures() = 0;
        std::cout << "[ RUN      ] " << test.name << "\n";
        try {
            test.function();
        } catch (const std::exception& error) {
            ++CurrentFailures();
            std::cout << "    uncaught exception: " << error.what() << "\n";
        } catch (...) {
            ++CurrentFailures();
            std::cout << "    uncaught non-standard exception\n";
        }
        if (CurrentFailures() == 0) {
            std::cout << "[       OK ] " << test.name << "\n";
        } else {
            ++failed_tests;
            std::cout << "[  FAILED  ] " << test.name << "\n";
        }
    }
    const std::size_t total = Registry().size();
    std::cout << "[==========] " << total << " tests ran: "
              << total - static_cast<std::size_t>(failed_tests) << " passed, " << failed_tests
              << " failed.\n";
    return failed_tests == 0 ? 0 : 1;
}

}  // namespace mini_test

#define TEST(name)                                                              \
    static void name();                                                         \
    static const ::mini_test::Registrar name##_registrar(#name, &name);         \
    static void name()

#define EXPECT_TRUE(condition)                                                  \
    do {                                                                        \
        if (!(condition)) {                                                     \
            ::mini_test::ReportFailure(__FILE__, __LINE__,                      \
                                       "EXPECT_TRUE(" #condition ") failed");   \
        }                                                                       \
    } while (false)

#define EXPECT_FALSE(condition)                                                 \
    do {                                                                        \
        if (condition) {                                                        \
            ::mini_test::ReportFailure(__FILE__, __LINE__,                      \
                                       "EXPECT_FALSE(" #condition ") failed");  \
        }                                                                       \
    } while (false)

#define EXPECT_EQ(actual, expected)                                             \
    ::mini_test::CheckEqual((actual), (expected), #actual, #expected, __FILE__, \
                            __LINE__, std::string())

#define EXPECT_EQ_MSG(actual, expected, context)                                \
    ::mini_test::CheckEqual((actual), (expected), #actual, #expected, __FILE__, \
                            __LINE__, (context))

#define EXPECT_THROW(statement, exception_type)                                 \
    do {                                                                        \
        bool caught = false;                                                    \
        try {                                                                   \
            static_cast<void>(statement);                                       \
        } catch (const exception_type&) {                                       \
            caught = true;                                                      \
        } catch (...) {                                                         \
        }                                                                       \
        if (!caught) {                                                          \
            ::mini_test::ReportFailure(__FILE__, __LINE__,                      \
                                       "EXPECT_THROW(" #statement ", "          \
                                       #exception_type ") did not throw");      \
        }                                                                       \
    } while (false)

#endif  // DSA_MINI_TEST_H
