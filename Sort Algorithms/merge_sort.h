#pragma once
#ifndef MERGE_SORT_H
#define MERGE_SORT_H

#include"insertion_sort.h"

#include"memory.hpp"

using std::swap;

template<class SrcIt, class DestIt, class Comp>
inline void _merge(SrcIt src, DestIt dest, const std::size_t begin, const std::size_t mid, const std::size_t end, Comp comp) {
#if defined(STABLE_MERGE_SORT)
#if defined(PING_PONG_MERGE)
	for (auto i = begin, j = mid + 1, k = begin; k <= end; ++k) {
		if (i > mid) {
			dest[k] = src[j++];
		}
		else if (j > end) {
			dest[k] = src[i++];
		}
		else if (static_cast<bool>(comp(src[j], src[i]))) {
			dest[k] = src[j++];
		}
		else {
			dest[k] = src[i++];
		}
	}
#else
	memory::copy(src + begin, src + end + 1, dest + begin);

	for (auto i = begin, j = mid + 1, k = begin; k <= end; ++k) {
		if (i > mid) {
			src[k] = dest[j++];
		}
		else if (j > end) {
			src[k] = dest[i++];
		}
		else if (static_cast<bool>(comp(dest[j], dest[i]))) {
			src[k] = dest[j++];
		}
		else {
			src[k] = dest[i++];
		}
	}
#endif // PING_PONG_MERGE
#else
	memory::copy(src + begin, src + mid + 1, dest + begin);
	std::reverse_copy(src + mid + 1, src + end + 1, dest + mid + 1);

	for (auto i = begin, j = end, k = begin; k <= end; ++k) {
		if (static_cast<bool>(comp(dest[j], dest[i]))) {
			src[k] = dest[j--];
		}
		else {
			src[k] = dest[i++];
		}
	}
#endif // STABLE_MERGE_SORT
}

template<class SrcIt, class DestIt, class Comp>
inline void _top_down_merge_sort(SrcIt src, DestIt dest, const std::size_t begin, const std::size_t end, Comp comp) {
	const auto count = end - begin + 1;
	if (count < 2) {
		return;
	}

#if defined(HYBRID_INSERTION_SORT)
	if (count < INSERTION_SORT_CUTOFF) {
#if defined(STABLE_MERGE_SORT) && defined(PING_PONG_MERGE)
		insertion_sort(dest + begin, dest + end + 1, comp);
#else
		insertion_sort(src + begin, src + end + 1, comp);
#endif // STABLE_MERGE_SORT && PING_PONG_MERGE
		return;
	}
#endif // HYBRID_INSERTION_SORT

	const auto mid = static_cast<std::size_t>(begin + (count - 1) / 2);

#if defined(STABLE_MERGE_SORT) && defined(PING_PONG_MERGE)
	_top_down_merge_sort(dest, src, begin, mid, comp);
	_top_down_merge_sort(dest, src, mid + 1, end, comp);

	if (!static_cast<bool>(comp(src[mid + 1], src[mid]))) {
		memory::copy(src + begin, src + end + 1, dest + begin);
		return;
	}
#else
	_top_down_merge_sort(src, dest, begin, mid, comp);
	_top_down_merge_sort(src, dest, mid + 1, end, comp);

	if (!static_cast<bool>(comp(src[mid + 1], src[mid]))) {
		return;
	}
#endif // STABLE_MERGE_SORT && PING_PONG_MERGE

	_merge(src, dest, begin, mid, end, comp);
}

template<class SrcIt, class DestIt, class Comp>
inline void _bottom_up_run(SrcIt src, DestIt dest, const std::size_t count, const std::size_t halfLength, Comp comp) {
	const auto fullLength = halfLength * 2;
	for (std::size_t begin = 0; begin < count; begin += fullLength) {
		const auto mid = begin + halfLength - 1;
		const auto end = std::min(begin + fullLength - 1, count - 1);
		if (mid >= end || !static_cast<bool>(comp(src[mid + 1], src[mid]))) {
#if defined(STABLE_MERGE_SORT) && defined(PING_PONG_MERGE)
			memory::copy(src + begin, src + end + 1, dest + begin);
#endif // STABLE_MERGE_SORT && PING_PONG_MERGE
			continue;
		}

		_merge(src, dest, begin, mid, end, comp);
	}
}

template<class SrcIt, class DestIt, class Comp>
inline void _bottom_up_merge_sort(SrcIt src, DestIt dest, const std::size_t count, Comp comp) {
	std::size_t halfLength = 1;

#if defined(HYBRID_INSERTION_SORT)
	for (std::size_t i = 0; i < count; i += INSERTION_SORT_CUTOFF) {
		insertion_sort(src + i, src + std::min(i + INSERTION_SORT_CUTOFF, count), comp);
	}
	halfLength = INSERTION_SORT_CUTOFF;
#endif // HYBRID_INSERTION_SORT

#if defined(STABLE_MERGE_SORT) && defined(PING_PONG_MERGE)
	bool jump = true;
	for (; halfLength < count; halfLength *= 2) {
		if (jump) {
			_bottom_up_run(src, dest, count, halfLength, comp);
		}
		else {
			_bottom_up_run(dest, src, count, halfLength, comp);
		}
		jump = !jump;
	}

	if (!jump) {
		memory::copy_n(dest, count, src);
	}
#else
	for (; halfLength < count; halfLength *= 2) {
		_bottom_up_run(src, dest, count, halfLength, comp);
	}
#endif // STABLE_MERGE_SORT && PING_PONG_MERGE
}

template<class T>
struct _MergeSortGuard {
	explicit _MergeSortGuard(const std::size_t count)
		: data(static_cast<T*>(memory::allocate(count, sizeof(T)))), constructed(0), allocated(count) {}

	_MergeSortGuard(const _MergeSortGuard&)				= delete;
	_MergeSortGuard& operator=(const _MergeSortGuard&)	= delete;

	~_MergeSortGuard() {
		if (data) {
			memory::destruct_n(data, constructed);
			memory::deallocate(data, allocated * sizeof(T));
		}
	}

	T* data;
	std::size_t constructed;
	std::size_t allocated;
};

template<class It, class Comp>
inline void _merge_sort(It first, It last, Comp comp) {
	if (first == last) {
		return;
	}

	const auto count = static_cast<std::size_t>(last - first);

	_MergeSortGuard<std::iter_value_t<It>> buffer(count);
	const auto dest = buffer.data;

#if defined(ITERATIVE_MERGE_SORT)
	memory::uninitialized_default_construct_n(dest, count);
	buffer.constructed = count;

	_bottom_up_merge_sort(first, dest, count, comp);
#else
	memory::uninitialized_copy_n(first, count, dest, dest + count);
	buffer.constructed = count;

#if defined(STABLE_MERGE_SORT) && defined(PING_PONG_MERGE)
	_top_down_merge_sort(dest, first, 0, count - 1, comp);
#else
	_top_down_merge_sort(first, dest, 0, count - 1, comp);
#endif // STABLE_MERGE_SORT && PING_PONG_MERGE
#endif // ITERATIVE_MERGE_SORT
}

template<std::random_access_iterator It, class Comp>
inline void merge_sort(It first, It last, Comp comp) {
	_merge_sort(std::move(first), std::move(last), comp);
}

template<std::random_access_iterator It>
inline void merge_sort(It first, It last) {
	_merge_sort(std::move(first), std::move(last), std::less<>{});
}
#endif // MERGE_SORT_H