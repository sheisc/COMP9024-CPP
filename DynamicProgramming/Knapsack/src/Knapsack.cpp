#include <cstdio>
#include <cassert>
#include <vector>
#include <algorithm>

#include "Knapsack.hpp"


// static long imgCount = 0;

/*
    The parameter 'count' represents the current index for appending an item in choices[].
 */
static void VisitChoiceDag(KnapsackInfo &knapsack, long row, long col, std::vector<long> &choices, long count) {
    if (row == 0) {
        // leaf node 
        printf("Choices: ");
        for (long i = 0; i < count; i++) {
            printf("%ld ", choices[i]);
        }
        printf("\n");
        return;
    } else {        
        if (col < ItemWeight(knapsack, row)) {
            //DpTableElement(knapsack, row, col) = DpTableElement(knapsack, row - 1, col);
            if (DpTableElement(knapsack, row - 1, col) > 0) {
                VisitChoiceDag(knapsack, row - 1, col, choices, count);
            }
        } else {
            long k = col - ItemWeight(knapsack, row);
            long included = ItemValue(knapsack, row) + DpTableElement(knapsack, row - 1, k);
            long excluded = DpTableElement(knapsack, row - 1, col);
            // count + 1: the item is included;  (row, col) --> (row - 1, k)
            if (included >= excluded && included > 0) {                
                choices[count] = row;
                VisitChoiceDag(knapsack, row - 1, k, choices, count + 1);
            }
            // count: the item is excluded; (row, col) --> (row - 1, col)
            if (included <= excluded && excluded > 0) {
                VisitChoiceDag(knapsack, row - 1, col, choices, count);
            }
        }
    }    
}

static void PrintAllChoices(KnapsackInfo &knapsack, long row, long col) {    
    long n = knapsack.numOfItems;
    std::vector<long> choices(n + 1);
    VisitChoiceDag(knapsack, row, col, choices, 0);
}

KnapsackInfo::KnapsackInfo(const std::vector<long> &values, const std::vector<long> &weights, long numbOfItems, long capacity):
    values(values.begin(), values.begin() + numbOfItems),
    weights(weights.begin(), weights.begin() + numbOfItems),
    numOfItems(numbOfItems),
    capacity(capacity),
    dpTable((numbOfItems + 1) * (capacity + 1), KNAPSACK_INVALID_VALUE),
    visited((numbOfItems + 1) * (capacity + 1), 0) {
}

void PrintKnapsack(KnapsackInfo &knapsack, long row, long col) {
    printf("%9s%9s%9s", "weights", "values", "item");
    for (long j = 0; j <= knapsack.capacity; j++) {
         printf("%9ld", j);
    }
    printf("\n");

    for (long i = 0; i <= knapsack.numOfItems; i++) {
        if (i != 0) {
            printf("%9ld%9ld%9ld", ItemWeight(knapsack, i), ItemValue(knapsack, i), i);
        } else {
            printf("%9s%9s%9s", " ", " ", " ");
        }
        for (long j = 0; j <= knapsack.capacity; j++) {
            printf("%9ld", DpTableElement(knapsack, i, j));
        }
        printf("\n");
    }
    printf("\n");

    PrintAllChoices(knapsack, row, col);    
}

static long GetMax(long a, long b) {
    return std::max(a, b);
}

long SolveKnapsackNoMem(KnapsackInfo &knapsack, long n, long cap) { 
    if (n == 0 || cap == 0) {
        return  0;
    } else if (ItemWeight(knapsack, n) > cap) {
        return SolveKnapsackNoMem(knapsack, n - 1, cap);
    } else {
        long value = ItemValue(knapsack, n);
        long weight = ItemWeight(knapsack, n);         
        long included = value + SolveKnapsackNoMem(knapsack, n - 1, cap - weight);
        long excluded = SolveKnapsackNoMem(knapsack, n - 1, cap);
        return GetMax(included, excluded);
    }
}

/*
    Top-down.

    Memorize the solutions for the solved sub-problems.
 */
long SolveKnapsackMem(KnapsackInfo &knapsack, long n, long cap) {
    assert(n >= 0 && n <= knapsack.numOfItems && cap >= 0 && cap <= knapsack.capacity);

    if (DpTableElement(knapsack, n, cap) != KNAPSACK_INVALID_VALUE) {
        return DpTableElement(knapsack, n, cap);
    }
    
    if (n == 0 || cap == 0) {
        DpTableElement(knapsack, n, cap) = 0;
    } else if (ItemWeight(knapsack, n) > cap) {
        DpTableElement(knapsack, n, cap) = SolveKnapsackMem(knapsack, n - 1, cap);
    } else {
        long k = cap - ItemWeight(knapsack, n);
        long included = ItemValue(knapsack, n) + SolveKnapsackMem(knapsack, n - 1, k);
        long excluded = SolveKnapsackMem(knapsack, n - 1, cap);
        DpTableElement(knapsack, n, cap) = GetMax(included, excluded);
    }
    return DpTableElement(knapsack, n, cap);
}

/*
    Bottom-up.
 */
long SolveKnapsackTabulation(KnapsackInfo &knapsack, long n, long cap) {
    assert(n >= 0 && n <= knapsack.numOfItems && cap >= 0 && cap <= knapsack.capacity);

    if (DpTableElement(knapsack, n, cap) != KNAPSACK_INVALID_VALUE) {
        return DpTableElement(knapsack, n, cap);
    }

    // row 0
    for (long col = 0; col <= knapsack.capacity; col++) {
        DpTableElement(knapsack, 0, col) = 0;
    }
    // col 0
    for (long row = 0; row <= knapsack.numOfItems; row++) {
        DpTableElement(knapsack, row, 0) = 0;
    }    
    // other rows
    for (long row = 1; row <= knapsack.numOfItems; row++) {
        for (long col = 1; col <= knapsack.capacity; col++) {
            if (col < ItemWeight(knapsack, row)) {
                DpTableElement(knapsack, row, col) = DpTableElement(knapsack, row - 1, col);
            } else {
                long k = col - ItemWeight(knapsack, row);
                long included = ItemValue(knapsack, row) + DpTableElement(knapsack, row - 1, k);
                long excluded = DpTableElement(knapsack, row - 1, col);
                DpTableElement(knapsack, row, col) = GetMax(included, excluded);
            }
        }
    }
    return DpTableElement(knapsack, n, cap);
}


