#ifndef HEAP_SORT_HPP
#define HEAP_SORT_HPP

#include <vector>
#include "Heap2Dot.hpp"

constexpr const char *SORT_ALG_NAME = "HeapSort";

void HeapSort(std::vector<ArrayElementTy> &arr);

void TestHeapSort();

#endif
