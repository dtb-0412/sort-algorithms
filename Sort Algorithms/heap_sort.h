#pragma once
#ifndef HEAP_SORT_H
#define HEAP_SORT_H

#include<algorithm>

using std::swap;

template<class It, class Comp>
inline void _heapify(It first, std::size_t count, std::size_t pos, Comp comp) {
	auto root = pos;
	for (auto begin = 2 * pos + 1, end = std::min(begin + 2, count); begin < end; ++begin) {
		if (static_cast<bool>(comp(first[root], first[begin]))) {
			root = begin;
		}
	}

	if (root != pos) {
		swap(first[pos], first[root]);
		_heapify(first, count, root, comp);
	}
}

template<class It, class Comp>
inline void _heap_sort(It first, It last, Comp comp) {
	// Build heap
	auto count = static_cast<std::size_t>(last - first);
	for (auto pos = static_cast<std::size_t>(count / 2 - 1);; --pos) { // pos >= 0
		_heapify(first, count, pos, comp);

		if (pos == 0) {
			break;
		}
	}
	// Extract the root element and rebuild the heap
	while (--count > 0) {
		swap(*first, first[count]);
		_heapify(first, count, 0, comp);
	}
}

template<std::random_access_iterator It, class Comp>
inline void heap_sort(It first, It last, Comp comp) {
	_heap_sort(std::move(first), std::move(last), comp);
}

template<std::random_access_iterator It>
inline void heap_sort(It first, It last) {
	_heap_sort(std::move(first), std::move(last), std::less<>{});
}
#endif // HEAP_SORT_H