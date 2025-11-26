#pragma once
#ifndef HEAP_SORT_H
#define HEAP_SORT_H

#include<algorithm>

#include"type_traits.hpp"

using std::swap;

template<typename RandIt, typename Compare>
void _heapify(RandIt first, std::size_t count, std::size_t pos, Compare comp) {
	std::size_t root = pos;
	for (std::size_t begin = 2 * pos + 1, end = std::min(begin + 2, count); begin < end; ++begin) {
		if (comp(first[root], first[begin])) {
			root = begin;
		}
	}

	if (root != pos) {
		swap(first[pos], first[root]);
		_heapify(first, count, root, comp);
	}
}

template<typename RandIt, typename Compare = std::less<>,
	std::enable_if_t<traits::IsRandomIter<RandIt>, bool> = true>
void heapSort(RandIt first, RandIt last, Compare comp = Compare{}) {
	// Build heap
	std::size_t count = last - first;
	for (std::size_t pos = count / 2 - 1;; --pos) { // pos >= 0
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
#endif // HEAP_SORT_H