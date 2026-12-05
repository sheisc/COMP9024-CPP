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
    if (col == 0) {
        // leaf node 
        printf("Choices: ");
        for (long i = 0; i < count; i++) {
            printf("%ld ", choices[i]);
        }
        printf("\n");
        return;
    } else {        
        long k = col - ItemWeight(knapsack, row);
        if (k >= 0 && DpTableElement(knapsack, row, k) > 0) {
            choices[count] = ItemWeight(knapsack, row);
            // count + 1:  the item included
            VisitChoiceDag(knapsack, row, k, choices, count + 1);
        }
        
        if (row - 1 >= 0 && DpTableElement(knapsack, row - 1, col) > 0) {
            // count: the item excluded
            VisitChoiceDag(knapsack, row - 1, col, choices, count);
        }
    }    
}

static void PrintAllChoices(KnapsackInfo &knapsack, long row, long col) {       
    long capacity = knapsack.capacity;
    // FIXME:  
    std::vector<long> choices(capacity + 1);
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

/*
    Top-down.

    Memorize the solutions for the solved sub-problems.
 */
long SolveKnapsackMem(KnapsackInfo &knapsack, long n, long cap) {
    assert(n >= 0 && n <= knapsack.numOfItems && cap >= 0 && cap <= knapsack.capacity);

    if (DpTableElement(knapsack, n, cap) != KNAPSACK_INVALID_VALUE) {
        return DpTableElement(knapsack, n, cap);
    }    

    if (cap == 0) {
        DpTableElement(knapsack, n, cap) = 1;
    } else if (n == 0){
        DpTableElement(knapsack, n, cap) = 0;
    } else if (ItemWeight(knapsack, n) > cap) {
        DpTableElement(knapsack, n, cap) = SolveKnapsackMem(knapsack, n - 1, cap);
    } else {
        long k = cap - ItemWeight(knapsack, n);
        long included = SolveKnapsackMem(knapsack, n, k);
        long excluded = SolveKnapsackMem(knapsack, n - 1, cap);
        DpTableElement(knapsack, n, cap) = included + excluded;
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
    for (long col = 1; col <= knapsack.capacity; col++) {
        DpTableElement(knapsack, 0, col) = 0;
    }
    // col 0
    for (long row = 0; row <= knapsack.numOfItems; row++) {
        DpTableElement(knapsack, row, 0) = 1;
    }
    // other rows
    for (long row = 1; row <= knapsack.numOfItems; row++) {
        for (long col = 1; col <= knapsack.capacity; col++) {
            if (col < ItemWeight(knapsack, row)) {
                DpTableElement(knapsack, row, col) = DpTableElement(knapsack, row - 1, col);
            } else {
                long k = col - ItemWeight(knapsack, row);
                long included = DpTableElement(knapsack, row, k);
                long excluded = DpTableElement(knapsack, row - 1, col);
                DpTableElement(knapsack, row, col) = included + excluded;
            }
        }
    }
    return DpTableElement(knapsack, n, cap);
}


