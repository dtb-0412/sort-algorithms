#pragma once
#ifndef SELECTION_SORT_H
#define SELECTION_SORT_H

constexpr int STL_SELECTION_CUTOFF = 32;

#include<algorithm>

using std::swap;

template<class It, class Comp>
inline void _selection_sort(It first, It last, Comp comp) {
	if (first == last) {
		return;
	}

	const auto count = std::ranges::distance(first, last);
#if defined(STL_SELECTION_SORT)
	// Selection sort using STL functions for large ranges
	if (count > STL_SELECTION_CUTOFF) {
		for (; first != last; ++first) {
			const auto minIter = std::min_element(first, last, comp);
			swap(*first, *minIter);
		}
		return;
	}
#endif // STL_SELECTION_SORT
	auto i = first;
	auto j = std::ranges::prev(last);
	for (auto k = count / 2; k > 0; --k) {
		auto minIter = i, maxIter = j;

		const auto end = std::ranges::next(j);
		for (auto begin = i; begin != end; ++begin) {
			const auto key = *begin;
			if (static_cast<bool>(comp(*maxIter, key))) {
				maxIter = begin;
				continue;
			}

			if (static_cast<bool>(comp(key, *minIter))) {
				minIter = begin;
				continue;
			}

			const auto maxKey = *maxIter;
			swap(*i, *minIter);
			swap(*j, *minIter == maxKey ? *minIter : *maxIter);
		}
	}
}

template<std::bidirectional_iterator It, class Comp>
inline void selection_sort(It first, It last, Comp comp) {
	_selection_sort(std::move(first), std::move(last), comp);
}

template<std::bidirectional_iterator It>
inline void selection_sort(It first, It last) {
	_selection_sort(std::move(first), std::move(last), std::less<>{});
}
#endif // SELECTION_SORT_H