#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <numeric>
#include <optional>
#include <utility>
#include <vector>

namespace algolab {

template <typename T>
std::vector<T> merge_sort(std::vector<T> values) {
    if (values.size() < 2) {
        return values;
    }

    const auto middle = values.begin() + static_cast<std::ptrdiff_t>(values.size() / 2);
    auto left = merge_sort(std::vector<T>(values.begin(), middle));
    auto right = merge_sort(std::vector<T>(middle, values.end()));

    std::vector<T> sorted;
    sorted.reserve(values.size());
    std::merge(left.begin(), left.end(), right.begin(), right.end(),
               std::back_inserter(sorted));
    return sorted;
}

template <typename T>
std::optional<std::size_t> binary_search_index(const std::vector<T>& sorted,
                                               const T& target) {
    const auto position = std::lower_bound(sorted.begin(), sorted.end(), target);
    if (position == sorted.end() || !(*position == target)) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(position - sorted.begin());
}

inline std::uint64_t gcd(std::uint64_t lhs, std::uint64_t rhs) noexcept {
    return std::gcd(lhs, rhs);
}

}  // namespace algolab
