#pragma once
#ifndef INSERTION_SORT_H
#define INSERTION_SORT_H

#include<algorithm>

#include"type_traits.hpp"

using std::swap;

template<typename RandIt, typename Compare = std::less<>,
	std::enable_if_t<traits::IsRandomIter<RandIt>, bool> = true>
void insertionSort(RandIt first, RandIt last, Compare comp = Compare{}) {
	for (RandIt i = first + 1; i < last; ++i) {
		const auto key = *i;
		for (RandIt j = i - 1;; --j) {
			if (j < first || comp(*j, key)) {
				*(j + 1) = key;
				break;
			}

			*(j + 1) = *j;
		}
	}
}
#endif // INSERTION_SORT_H