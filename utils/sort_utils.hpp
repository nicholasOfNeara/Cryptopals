#pragma once

#include "includes.hpp"

template <typename T>
void sortPairsDescending(std::vector<std::pair<T, double>>& pairs) {
    std::sort(pairs.begin(), pairs.end(), [](const auto& a, const auto& b) { return b.second < a.second; });
}

template <typename T>
void sortPairsAscending(std::vector<std::pair<T, double>>& pairs) {
    std::sort(pairs.begin(), pairs.end(), [](const auto& a, const auto& b) { return a.second < b.second; });
}