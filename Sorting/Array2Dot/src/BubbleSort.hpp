#ifndef BUBBLE_SORT_HPP
#define BUBBLE_SORT_HPP

#include <vector>
#include "Array2Dot.hpp"

constexpr const char *SORT_ALG_NAME = "BubbleSort";

void BubbleSort(std::vector<ArrayElementTy> &arr);

void TestBubbleSort();

#endif
