#pragma once
#include <algorithm>
#include <functional>
#include <iterator>
#include <map>
#include <vector>
#include <stdexcept>
#include <cstdint>
#include <type_traits>

template<class Range, class Compare = std::less<>>
void insertionSort(Range& values, Compare compare = {}) {
    for (auto current = std::begin(values); current != std::end(values); ++current)
        for (auto position = current; position != std::begin(values) && compare(*position, *std::prev(position)); --position)
            std::iter_swap(position, std::prev(position));
}

template<class Range, class Index>
void countByIndex(Range& values, Index index, std::size_t size) {
    using T = typename std::iterator_traits<decltype(std::begin(values))>::value_type;
    std::vector<std::size_t> counts(size, 0);
    std::vector<T> result(std::begin(values), std::end(values));
    for (const auto& value : values) ++counts[index(value)];
    for (std::size_t i = 1; i < size; ++i) counts[i] += counts[i-1];
    for (auto it = std::rbegin(values); it != std::rend(values); ++it)
        result[--counts[index(*it)]] = *it;
    std::copy(result.begin(), result.end(), std::begin(values));
}

template<class Range, class Key>
void countingSort(Range& values, Key key) {
    auto first = std::begin(values), last = std::end(values);
    if (first == last) return;
    using K = std::decay_t<decltype(key(*first))>;
    if constexpr (std::is_integral_v<K>) {
        auto bounds = std::minmax_element(first,last,[&](const auto& a,const auto& b){return key(a)<key(b);});
        auto low = static_cast<std::uint64_t>(key(*bounds.first));
        auto span = static_cast<std::uint64_t>(key(*bounds.second)) - low;
        constexpr std::uint64_t maxSpan = 1000000;
        if (span > maxSpan) throw std::length_error("Key range too large");
        countByIndex(values,[&](const auto& value){return static_cast<std::uint64_t>(key(value))-low;},span+1);
    } else {
        std::map<K,std::size_t> ranks;
        for (const auto& value : values) ranks.try_emplace(key(value),0);
        std::size_t rank = 0;
        for (auto& entry : ranks) entry.second = rank++;
        countByIndex(values,[&](const auto& value){return ranks.at(key(value));},rank);
    }
}
template<class Range>
void countingSort(Range& values) { countingSort(values, [](const auto& value){return value;}); }
