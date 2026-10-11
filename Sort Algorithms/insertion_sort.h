#pragma once
#ifndef INSERTION_SORT_H
#define INSERTION_SORT_H

constexpr int INSERTION_SORT_CUTOFF = 16;

#include<algorithm>

using std::swap;

template<class It, class Comp>
inline void _insertion_sort(It first, It last, Comp comp) {
	if (first == last) {
		return;
	}

	for (auto i = std::ranges::next(first); i != last; ++i) {
		const auto key = std::move(*i);
		
		auto j = i;
		while (j != first) {
			auto prev = std::ranges::prev(j);
			if (static_cast<bool>(comp(*prev, key))) {
				break;
			}

			*j = std::move(*prev);
			j = prev;
		}
		*j = std::move(key);
	}
}

template<std::bidirectional_iterator It, class Comp>
inline void insertion_sort(It first, It last, Comp comp) {
	_insertion_sort(std::move(first), std::move(last), comp);
}

template<std::bidirectional_iterator It>
inline void insertion_sort(It first, It last) {
	_insertion_sort(std::move(first), std::move(last), std::less<>{});
}
#endif // INSERTION_SORT_H