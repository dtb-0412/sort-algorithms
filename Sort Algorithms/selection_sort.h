#pragma once
#ifndef SELECTION_SORT_H
#define SELECTION_SORT_H

constexpr int STL_SELECTION_CUTOFF = 32;

#include<algorithm>

#include"type_traits.hpp"

using std::swap;

template<typename RandIt, typename Compare = std::less<>,
	std::enable_if_t<traits::IsRandomIter<RandIt>, bool> = true>
void selectionSort(RandIt first, RandIt last, Compare comp = Compare{}) {
#if defined(STL_SELECTION_SORT)
	// Selection sort using STL functions for large ranges
	if (STL_SELECTION_CUTOFF < last - first) {
		for (; first != last; ++first) {
			const auto minIter = std::min_element(first, last, comp);
			swap(*first, *minIter);
		}
		return;
	}
#endif // STL_SELECTION_SORT
	for (RandIt i = first, j = last - 1; i < j; ++i, --j) {
		RandIt minIt = i, maxIt = i;
		for (RandIt k = i; k <= j; ++k) {
			const auto val = *k;
			if (comp(*maxIt, val)) {
				maxIt = k;
				continue;
			}

			if (comp(val, *minIt)) {
				minIt = k;
				continue;
			}
		}

		const auto maxVal = *maxIt;
		swap(*i, *minIt);
		swap(*j, (*minIt == maxVal ? *minIt : *maxIt));
	}
}
#endif // SELECTION_SORT_H