#pragma warning(disable:4996)

#define _ITERATOR_DEBUG_LEVEL 0 // Disable iterator debugging feature

#define STL_SELECTION_SORT
#define MEDIAN_OF_THREE
#define HYBRID_INSERTION_SORT
#define TAIL_CALL_ELIMINATION
#define THREE_WAY_QUICK_SORT
#define ITERATIVE_MERGE_SORT
#define STABLE_MERGE_SORT

#include<vector>

#include"random.hpp"
#include"utility.hpp"
#include"bubble_sort.h"
#include"insertion_sort.h"
#include"selection_sort.h"
#include"heap_sort.h"
#include"quick_sort.h"
#include"merge_sort.h"

using namespace std;

enum SORT_ALGORITHMS {
	BUBBLE_SORT,
	INSERTION_SORT,
	SELECTION_SORT,
	HEAP_SORT,
	QUICK_SORT,
	MERGE_SORT
};

template<class T, class TimeUnit, std::size_t Size>
void benchmark(initializer_list<SORT_ALGORITHMS> algorithms, random::RandomGenerator<>& rng) {
	// Generate benchmark data
	vector<T> data(Size);
	rng(data.begin(), data.end());
	
	// Sort with std::sort() for comparison
	vector<T> stdSortData(data);
	const auto stdSortTime = util::timing<TimeUnit>([&]() { sort(stdSortData.begin(), stdSortData.end()); });
	cout << "Sort " << Size << " elements\n";
	cout << "std::sort() - " << stdSortTime << " " << util::toStr<TimeUnit>() << "\n\n";

	// Execute sort algorithms sequentially on the same data set
	vector<T> sortData;
	sortData.reserve(Size);
	for (const auto algorithm : algorithms) {
		sortData.assign(data.begin(), data.end());

		size_t sortTime = 0;
		switch (algorithm) {
			case BUBBLE_SORT: {
				cout << "Bubble sort: ";
				sortTime = util::timing<TimeUnit>([&]() {
					bubbleSort(sortData.begin(), sortData.end());
				});
				break;
			};
			case INSERTION_SORT: {
				cout << "Insertion sort";
				sortTime = util::timing<TimeUnit>([&]() {
					insertionSort(sortData.begin(), sortData.end());
				});
				break;
			};
			case SELECTION_SORT: {
				cout << "Selection sort";
				sortTime = util::timing<TimeUnit>([&]() {
					selectionSort(sortData.begin(), sortData.end());
				});
				break;
			};
			case HEAP_SORT: {
				cout << "Heap sort";
				sortTime = util::timing<TimeUnit>([&]() {
					heapSort(sortData.begin(), sortData.end());
				});
				break;
			};
			case QUICK_SORT: {
				cout << "Quick sort";
				sortTime = util::timing<TimeUnit>([&]() {
					quickSort(sortData.begin(), sortData.end());
				});
				break;
			};
			case MERGE_SORT: {
				cout << "Merge sort";
				sortTime = util::timing<TimeUnit>([&]() {
					mergeSort(sortData.begin(), sortData.end());
				});
				break;
			};
			default: {
				cout << "Unknown algorithm";
				return;
			}
		};
		cout << " - " << sortTime << " " << util::toStr<TimeUnit>() << "\n";
		cout << "Result: " << (sortData == stdSortData ? " Correct" : " Not correct") << "\n\n";
	}
	return;
}

int main() {
	const size_t size	= 10000;
	const size_t range	= size / 2;

	random::RandomGenerator rng(0, range);
	benchmark<int, MicroSecs, size>({
		BUBBLE_SORT,
		INSERTION_SORT,
		SELECTION_SORT,
		HEAP_SORT,
		QUICK_SORT,
		MERGE_SORT
	}, rng);

	cout << "\nPress any key to continue...";
	cin.get();
	return 0;
}