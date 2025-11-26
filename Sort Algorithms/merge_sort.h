#pragma once
#ifndef MERGE_SORT_H
#define MERGE_SORT_H

#include<algorithm>

#include"type_traits.hpp"
#include"insertion_sort.h"

using std::swap;

template<class SrcPtr, class DestPtr, class Compare>
void _bottomUpMerge(SrcPtr src, DestPtr dest, const std::size_t begin, const std::size_t mid, const std::size_t end, Compare comp) {
#if defined(STABLE_MERGE_SORT)
	std::copy(src + begin, src + end + 1, dest + begin);

	for (std::size_t i = begin, j = mid + 1, k = begin; k <= end; ++k) {
		if (i > mid)						src[k] = dest[j++];
		else if (j > end)					src[k] = dest[i++];
		else if (comp(dest[j], dest[i]))	src[k] = dest[j++];
		else								src[k] = dest[i++];
	}
#else
	std::copy(src + begin, src + mid + 1, dest + begin);
	std::reverse_copy(src + mid + 1, src + end + 1, dest + mid + 1);

	for (std::size_t i = begin, j = end, k = begin; k <= end; ++k) {
		if (comp(dest[j], dest[i])) {
			src[k] = dest[j--];
		}
		else {
			src[k] = dest[i++];
		}
	}
#endif // STABLE_MERGE_SORT
}

template<class SrcPtr, class DestPtr, class Compare>
void _topDownMerge(SrcPtr src, DestPtr dest, const std::size_t begin, const std::size_t mid, const std::size_t end, Compare comp) {
	for (std::size_t i = begin, j = mid + 1, k = begin; k <= end; ++k) {
		if (i > mid)					dest[k] = src[j++];
		else if (j > end)				dest[k] = src[i++];
		else if (comp(src[j], src[i]))	dest[k] = src[j++];
		else							dest[k] = src[i++];
	}
}

template<class SrcPtr, class DestPtr, class Compare>
void _mergeSortBase(SrcPtr src, DestPtr dest, const std::size_t begin, const std::size_t end, Compare comp) {
	const std::size_t count = end - begin + 1;
	if (count < 2) {
		return;
	}
#if defined(HYBRID_INSERTION_SORT)
	if (count < 8) {
		return insertionSort(dest + begin, dest + end + 1, comp);
	}
#endif // HYBRID_INSERTION_SORT
	const std::size_t mid = begin + (count - 1) / 2;
	_mergeSortBase(dest, src, begin, mid, comp);
	_mergeSortBase(dest, src, mid + 1, end, comp);

	if (!comp(src[mid + 1], src[mid])) {
		std::copy(src + begin, src + end + 1, dest + begin);
		return;
	}

	_topDownMerge(src, dest, begin, mid, end, comp);
}

template<class RandIt, class Compare = std::less<>>
void mergeSort(RandIt first, RandIt last, Compare comp = Compare{}) {
	using value_type = typename std::iterator_traits<RandIt>::value_type;

	const std::size_t count = last - first;
	const auto dest = static_cast<value_type*>(new value_type[count]);
#if defined(ITERATIVE_MERGE_SORT)
	for (std::size_t halfLength = 1; halfLength < count;) {
		const std::size_t fullLength = halfLength * 2;
		for (std::size_t i = 0; i < count - halfLength; i += fullLength) {
			_bottomUpMerge(first, dest, i, i + halfLength - 1, std::min(i + fullLength - 1, count - 1), comp);
		}
		halfLength = fullLength;
	}
#else
	std::copy(first, last, dest);
	_mergeSortBase(dest, first, 0, count - 1, comp);
#endif // ITERATIVE_MERGE_SORT
	delete[] dest;
}
#endif // MERGE_SORT_H