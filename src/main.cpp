#include "algorithms.hpp"

#include <algorithm>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

namespace {

bool parse_integer(std::string_view text, int& value) {
    const auto result = std::from_chars(text.data(), text.data() + text.size(), value);
    return result.ec == std::errc{} && result.ptr == text.data() + text.size();
}

bool parse_unsigned(std::string_view text, std::uint64_t& value) {
    const auto result = std::from_chars(text.data(), text.data() + text.size(), value);
    return result.ec == std::errc{} && result.ptr == text.data() + text.size();
}

void print_usage(std::ostream& output) {
    output << "C++ Algorithms Lab
"
           << "Usage:
"
           << "  algolab sort <integer>...
"
           << "  algolab search <target> <sorted integer>...
"
           << "  algolab gcd <non-negative integer> <non-negative integer>
"
           << "  algolab --help
";
}

int invalid_integer(std::string_view text) {
    std::cerr << "error: invalid integer '" << text << "'
";
    return 2;
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage(std::cout);
        return 0;
    }

    const std::string_view command(argv[1]);
    if (command == "--help" || command == "-h" || command == "help") {
        print_usage(std::cout);
        return 0;
    }

    if (command == "sort") {
        if (argc < 3) {
            std::cerr << "error: provide at least one integer to sort
";
            return 2;
        }

        std::vector<int> values;
        values.reserve(static_cast<std::size_t>(argc - 2));
        for (int index = 2; index < argc; ++index) {
            int value = 0;
            if (!parse_integer(argv[index], value)) {
                return invalid_integer(argv[index]);
            }
            values.push_back(value);
        }

        const auto sorted = algolab::merge_sort(std::move(values));
        std::cout << "sorted:";
        for (const int value : sorted) {
            std::cout << ' ' << value;
        }
        std::cout << '\n';
        return 0;
    }

    if (command == "search") {
        if (argc < 4) {
            std::cerr << "error: provide a target and at least one sorted integer
";
            return 2;
        }

        int target = 0;
        if (!parse_integer(argv[2], target)) {
            return invalid_integer(argv[2]);
        }

        std::vector<int> values;
        values.reserve(static_cast<std::size_t>(argc - 3));
        for (int index = 3; index < argc; ++index) {
            int value = 0;
            if (!parse_integer(argv[index], value)) {
                return invalid_integer(argv[index]);
            }
            values.push_back(value);
        }

        if (!std::is_sorted(values.begin(), values.end())) {
            std::cerr << "error: search values must be sorted in ascending order
";
            return 2;
        }

        const auto position = algolab::binary_search_index(values, target);
        if (!position) {
            std::cout << "not found\n";
            return 1;
        }
        std::cout << "found at index " << *position << '\n';
        return 0;
    }

    if (command == "gcd") {
        if (argc != 4) {
            std::cerr << "error: gcd expects exactly two non-negative integers
";
            return 2;
        }

        std::uint64_t lhs = 0;
        std::uint64_t rhs = 0;
        if (!parse_unsigned(argv[2], lhs)) {
            return invalid_integer(argv[2]);
        }
        if (!parse_unsigned(argv[3], rhs)) {
            return invalid_integer(argv[3]);
        }

        std::cout << algolab::gcd(lhs, rhs) << '\n';
        return 0;
    }

    std::cerr << "error: unknown command '" << command << "'\n";
    print_usage(std::cerr);
    return 2;
}
