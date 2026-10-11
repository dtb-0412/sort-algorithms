#pragma once
#ifndef BUBBLE_SORT_H
#define BUBBLE_SORT_H

#include<algorithm>

using std::swap;

template<class It, class Comp>
inline void _bubble_sort(It first, It last, Comp comp) {
	for (auto i = first; i < last; ++i) {
		bool isSwapped = false;

		const auto end = first + (last - i - 1);
		for (auto begin = first; begin < end; ++begin) {
			if (static_cast<bool>(comp(*(begin + 1), *begin))) {
				swap(*(begin + 1), *begin);
				isSwapped = true;
			}
		}

		if (!isSwapped) break;
	}
}

template<std::random_access_iterator It, class Comp>
inline void bubble_sort(It first, It last, Comp comp) {
	_bubble_sort(std::move(first), std::move(last), comp);
}

template<std::random_access_iterator It>
inline void bubble_sort(It first, It last) {
	_bubble_sort(std::move(first), std::move(last), std::less<>{});
}
#endif // BUBBLE_SORT_H