#pragma once
#include <algorithm>
#include <utility>
#include <vector>

namespace vnoi_extra {

template<class T>
std::vector<int> compress(const std::vector<T>& values, std::vector<T>* sorted_values = nullptr) {
    std::vector<T> sorted = values;
    std::sort(sorted.begin(), sorted.end());
    sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
    std::vector<int> result;
    result.reserve(values.size());
    for (const T& value : values) result.push_back(std::lower_bound(sorted.begin(), sorted.end(), value) - sorted.begin());
    if (sorted_values) *sorted_values = std::move(sorted);
    return result;
}

}  // namespace vnoi_extra
