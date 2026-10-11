#pragma warning(disable:4996)

#define _ITERATOR_DEBUG_LEVEL 0 // Disable iterator debugging feature

#define STL_SELECTION_SORT
#define MEDIAN_OF_THREE
#define HYBRID_INSERTION_SORT
#define TAIL_CALL_ELIMINATION
#define THREE_WAY_QUICK_SORT
#define ITERATIVE_MERGE_SORT
#define STABLE_MERGE_SORT
#define PING_PONG_MERGE

#include<vector>

#include"bubble_sort.h"
#include"insertion_sort.h"
#include"selection_sort.h"
#include"heap_sort.h"
#include"quick_sort.h"
#include"merge_sort.h"

#include"random.hpp"
#include"utility.hpp"

using namespace std;

enum SORT_ALGORITHMS {
	BUBBLE_SORT,
	INSERTION_SORT,
	SELECTION_SORT,
	HEAP_SORT,
	QUICK_SORT,
	MERGE_SORT
};

template<class Cont, class TimeUnit, std::size_t _size>
void benchmark(initializer_list<SORT_ALGORITHMS> algorithms, random::RandomGenerator<>& rng) {
	// Generate benchmark data
	std::vector<typename Cont::value_type> data(_size);
	rng.randomize(data.begin(), data.end());
	
	// Sort with std::sort() for benchmark
	Cont stlData(data);

	const auto stlTime = util::timing<TimeUnit>([&]() {
		std::sort(stlData.begin(), stlData.end());
	});
	std::cout << "Sort " << _size << " elements\n";
	std::cout << "std::sort() - " << util::to_string<TimeUnit>(stlTime) << " \n\n";

	// Execute sort algorithms sequentially on the same data set
	for (const auto algorithm : algorithms) {
		Cont myData(data.begin(), data.end());

		std::string myTime;
		switch (algorithm) {
			case BUBBLE_SORT: {
				std::cout << "Bubble sort: ";
				const auto result = util::timing<TimeUnit>([&]() {
					bubble_sort(myData.begin(), myData.end());
				});
				myTime = util::to_string<TimeUnit>(result);
				break;
			};
			case INSERTION_SORT: {
				std::cout << "Insertion sort";
				const auto result = util::timing<TimeUnit>([&]() {
					insertion_sort(myData.begin(), myData.end());
				});
				myTime = util::to_string<TimeUnit>(result);
				break;
			};
			case SELECTION_SORT: {
				std::cout << "Selection sort";
				const auto result = util::timing<TimeUnit>([&]() {
					selection_sort(myData.begin(), myData.end());
				});
				myTime = util::to_string<TimeUnit>(result);
				break;
			};
			case HEAP_SORT: {
				std::cout << "Heap sort";
				const auto result = util::timing<TimeUnit>([&]() {
					heap_sort(myData.begin(), myData.end());
				});
				myTime = util::to_string<TimeUnit>(result);
				break;
			};
			case QUICK_SORT: {
				std::cout << "Quick sort";
				const auto result = util::timing<TimeUnit>([&]() {
					quick_sort(myData.begin(), myData.end());
				});
				myTime = util::to_string<TimeUnit>(result);
				break;
			};
			case MERGE_SORT: {
				std::cout << "Merge sort";
				const auto result = util::timing<TimeUnit>([&]() {
					merge_sort(myData.begin(), myData.end());
				});
				myTime = util::to_string<TimeUnit>(result);
				break;
			};
			default: {
				std::cout << "Unknown algorithm";
				return;
			}
		};
		std::cout << " - " << myTime << " \n";
		std::cout << "Result: " << (myData == stlData ? " Correct" : " Not correct") << "\n\n";
	}
	return;
}

int main() {
	const std::size_t size	= 100000;
	const std::size_t range	= size / 2;

	random::RandomGenerator rng(0, range);
	benchmark<std::vector<int>, util::MicroSecs, size>({
		//BUBBLE_SORT,
		//INSERTION_SORT,
		//SELECTION_SORT,
		//HEAP_SORT,
		QUICK_SORT,
		MERGE_SORT
	}, rng);

	std::ranges::reverse_copy

	std::cout << "\nPress any key to continue...";
	std::cin.get();
	return 0;
}