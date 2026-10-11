#pragma once
#ifndef QUICK_SORT_H
#define QUICK_SORT_H

constexpr int MEDIAN_OF_THREE_CUTOFF = 40;

#include"insertion_sort.h"

using std::swap;

template<class It>
inline It _median_of_three(It first, It mid, It last) {
	return *first < *mid
		? (*mid < *last ? mid : *first < *last ? last : first)
		: (*last < *mid ? mid : *last < *first ? last : first);
}

template<class It, class Comp>
inline It _partition(It first, It last, Comp comp) {
	const auto count = static_cast<std::size_t>(last - first);
#if defined(MEDIAN_OF_THREE)
	// Pick the median of the first, middle and last element as pivot
	const auto pivot = *_median_of_three(first, first + static_cast<std::size_t>((count - 1) / 2), last - 1);
#else
	// Pick the middle element as pivot by default
	const auto pivot = *(first + static_cast<std::size_t>((count - 1) / 2));
#endif // MEDIAN_OF_THREE

	--last;
	while (true) {
		while (static_cast<bool>(comp(*first, pivot))) {
			++first;
		}

		while (static_cast<bool>(comp(pivot, *last))) {
			--last;
		}

		if (last <= first) {
			return last;
		}
		swap(*first++, *last--);
	}
}

template<class It, class Comp>
inline void _quick_sort_base(It first, It last, Comp comp) {
#if defined(TAIL_CALL_ELIMINATION)
	while (first < last - 1) {
#if defined(HYBRID_INSERTION_SORT)
		if (last - first < INSERTION_SORT_CUTOFF) {
			return insertion_sort(first, last, comp);
		}
#endif // HYBRID_INSERTION_SORT

		const auto pivot = _partition(first, last, comp);
		if (pivot - first < last - pivot) {
			_quick_sort_base(first, pivot + 1, comp);
			first = pivot + 1;
		}
		else {
			_quick_sort_base(pivot + 1, last, comp);
			last = pivot + 1;
		}
	}
#else
	if (last - first < 2) {
		return;
	}

#if defined(HYBRID_INSERTION_SORT)
	if (last - first < INSERTION_SORT_CUTOFF) {
		return insertion_sort(first, last, comp);
	}
#endif // HYBRID_INSERTION_SORT

	const auto pivot = _partition(first, last, comp);

	_quick_sort_base(first, pivot + 1, comp);
	_quick_sort_base(pivot + 1, last, comp);
#endif // TAIL_CALL_ELIMINATION
}

template<class It, class Comp>
inline void _three_way_quick_sort(It first, It last, Comp comp) {
	const auto count = static_cast<std::size_t>(last - first);
	if (count < 2) {
		return;
	}

#if defined(HYBRID_INSERTION_SORT)
	if (count < INSERTION_SORT_CUTOFF) {
		return insertion_sort(first, last, comp);
	}
#endif // HYBRID_INSERTION_SORT

#if defined(MEDIAN_OF_THREE)
	if (count < MEDIAN_OF_THREE_CUTOFF) {
		// Use median of 3
		const auto median = _median_of_three(first, first + static_cast<std::size_t>(count / 2), last - 1);
		swap(*median, *first);
	}
	else {
		// Use Tukey's ninther
		const auto eps = static_cast<std::size_t>(count / 8);
		const auto mid = first + static_cast<std::size_t>(count / 2);

		const auto median1 = _median_of_three(first, first + eps, first + eps + eps);
		const auto median2 = _median_of_three(mid - eps, mid, mid + eps);
		const auto median3 = _median_of_three(last - eps - eps - 1, last - eps - 1, last - 1);
		const auto ninther = _median_of_three(median1, median2, median3);
		swap(*ninther, *first);
	}
#endif // MEDIAN_OF_THREE

	// Bentley-McIlroy 3-way partitioning
	std::size_t i = 0, j = count;
	std::size_t p = 0, q = count;
	for (const auto pivot = *first;;) { // i < j
		while (static_cast<bool>(comp(first[++i], pivot))) {
			if (i == count - 1) {
				break;
			}
		}

		while (static_cast<bool>(comp(pivot, first[--j]))) {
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

	_three_way_quick_sort(first, first + j + 1, comp);
	_three_way_quick_sort(first + i, last, comp);
}

template<class It, class Comp>
inline void _quick_sort(It first, It last, Comp comp) {
#if defined(THREE_WAY_QUICK_SORT)
	return _three_way_quick_sort(first, last, comp);
#else
	return _quick_sort_base(first, last, comp);
#endif // THREE_WAY_QUICK_SORT
}

template<std::random_access_iterator It, class Comp>
inline void quick_sort(It first, It last, Comp comp) {
	_quick_sort(std::move(first), std::move(last), comp);
}

template<std::random_access_iterator It>
inline void quick_sort(It first, It last) {
	_quick_sort(std::move(first), std::move(last), std::less<>{});
}
#endif // QUICK_SORT_H