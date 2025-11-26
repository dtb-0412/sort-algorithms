#pragma once
#ifndef QUICK_SORT_H
#define QUICK_SORT_H

constexpr int MEDIAN_OF_THREE_CUTOFF	= 40;

#include<algorithm>

#include"type_traits.hpp"
#include"insertion_sort.h"

using std::swap;

template<typename RandIt>
RandIt _medianOfThree(RandIt first, RandIt mid, RandIt last) {
	return (*first < *mid ?
		(*mid < *last ? mid : *first < *last ? last : first) :
		(*last < *mid ? mid : *last < *first ? last : first));
}

template<typename RandIt, typename Compare>
RandIt _partition(RandIt first, RandIt last, Compare comp) {
	const std::size_t count = last - first;
#if defined(MEDIAN_OF_THREE)
	// Pick the median of the first, middle and last element as pivot
	const auto pivot = *_medianOfThree(first, first + (count - 1) / 2, last - 1);
#else
	// Pick the middle element as pivot by default
	const auto pivot = *(first + (count - 1) / 2);
#endif // MEDIAN_OF_THREE
	--last;
	while (true) {
		while (comp(*first, pivot)) {
			++first;
		}

		while (comp(pivot, *last)) {
			--last;
		}

		if (last <= first) {
			return last;
		}
		swap(*first++, *last--);
	}
}

template<typename RandIt, typename Compare>
void _quickSortBase(RandIt first, RandIt last, Compare comp) {
#if defined(TAIL_CALL_ELIMINATION)
	while (first < last - 1) {
#if defined(HYBRID_INSERTION_SORT)
		if (last - first < 8) {
			return insertionSort(first, last, comp);
		}
#endif // HYBRID_INSERTION_SORT
		const RandIt pivotIt = _partition(first, last, comp);
		if (pivotIt - first < last - pivotIt) {
			_quickSortBase(first, pivotIt + 1, comp);
			first = pivotIt + 1;
		}
		else {
			_quickSortBase(pivotIt + 1, last, comp);
			last = pivotIt + 1;
		}
	}
#else
	if (last - first < 2) {
		return;
	}
#if defined(HYBRID_INSERTION_SORT)
	if (last - first < 8) {
		return insertionSort(first, last, comp);
	}
#endif // HYBRID_INSERTION_SORT
	const RandIt pivotIt = _partition(first, last, comp);

	_quickSortBase(first, pivotIt + 1, comp);
	_quickSortBase(pivotIt + 1, last, comp);
#endif // TAIL_CALL_ELIMINATION
}

template<typename RandIt, typename Compare>
void _threeWayQuickSort(RandIt first, RandIt last, Compare comp) {
	const std::size_t count = last - first;
	if (count < 2) {
		return;
	}
#if defined(HYBRID_INSERTION_SORT)
	if (count < 8) {
		// Cutoff to insertion sort
		return insertionSort(first, last, comp);
	}
#endif // HYBRID_INSERTION_SORT
#if defined(MEDIAN_OF_THREE)
	if (count < MEDIAN_OF_THREE_CUTOFF) {
		// Use median of 3
		const auto median = _medianOfThree(first, first + count / 2, last - 1);
		swap(*median, *first);
	}
	else {
		// Use Tukey's ninther
		const auto eps = count / 8;
		const auto mid = first + count / 2;
		const auto median1 = _medianOfThree(first, first + eps, first + eps + eps);
		const auto median2 = _medianOfThree(mid - eps, mid, mid + eps);
		const auto median3 = _medianOfThree(last - eps - eps - 1, last - eps - 1, last - 1);
		const auto ninther = _medianOfThree(median1, median2, median3);
		swap(*ninther, *first);
	}
#endif // MEDIAN_OF_THREE
	// Bentley-McIlroy 3-way partitioning
	std::size_t i = 0, j = count;
	std::size_t p = 0, q = count;
	for (const auto pivot = *first;;) { // i < j
		while (comp(first[++i], pivot)) {
			if (i == count - 1) {
				break;
			}
		}

		while (comp(pivot, first[--j])) {
			if (j == 0) {
				break;
			}
		}
		// Pointers cross
		if (i == j && first[i] == pivot) {
			swap(first[++p], first[i]);
		}
		if (j <= i) {
			break;
		}

		swap(first[i], first[j]);
		if (first[i] == pivot) {
			swap(first[++p], first[i]);
		}
		if (first[j] == pivot) {
			swap(first[--q], first[j]);
		}
	}

	i = j + 1;
	for (std::size_t k = 0; k <= p; ++k) {
		swap(first[k], first[j--]);
	}
	for (std::size_t k = count - 1; k >= q; --k) {
		swap(first[k], first[i++]);
	}

	_threeWayQuickSort(first, first + j + 1, comp);
	_threeWayQuickSort(first + i, last, comp);
}

template<typename RandIt, typename Compare = std::less<>,
	std::enable_if_t<traits::IsRandomIter<RandIt>, bool> = true>
void quickSort(RandIt first, RandIt last, Compare comp = Compare{}) {
#if defined(THREE_WAY_QUICK_SORT)
	return _threeWayQuickSort(first, last, comp);
#else
	return _quickSortBase(first, last, comp);
#endif // THREE_WAY_QUICK_SORT
}
#endif // QUICK_SORT_H