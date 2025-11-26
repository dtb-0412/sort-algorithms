#pragma once
#ifndef BUBBLE_SORT_H
#define BUBBLE_SORT_H

#include<algorithm>

#include"type_traits.hpp"

using std::swap;

template<typename RandIt, typename Compare = std::less<>,
	std::enable_if_t<traits::IsRandomIter<RandIt>, bool> = true>
void bubbleSort(RandIt first, RandIt last, Compare comp = Compare{}) {
	for (RandIt i = first; i < last; ++i) {
		bool isSwapped = false;
		const RandIt end = first + (last - i - 1);
		for (RandIt begin = first; begin < end; ++begin) {
			if (comp(*(begin + 1), *begin)) {
				swap(*(begin + 1), *begin);
				isSwapped = true;
			}
		}

		if (!isSwapped) break;
	}
}
#endif // BUBBLE_SORT_H