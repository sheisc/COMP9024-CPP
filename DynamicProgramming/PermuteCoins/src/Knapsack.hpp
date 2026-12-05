#ifndef KNAPSACK_HPP
#define KNAPSACK_HPP

#include <vector>

constexpr long KNAPSACK_INVALID_VALUE = -1;

struct KnapsackInfo {
    std::vector<long> values;
    std::vector<long> weights;
    long numOfItems;
    long capacity;
    std::vector<long> dpTable;
    // for visualizing the algorithm
    std::vector<int> visited;

    // Replaces CreateKnapsackInfo() in C; the memory is released automatically (RAII),
    // so there is no need for ReleaseKnapsackInfo().
    KnapsackInfo(const std::vector<long> &values, const std::vector<long> &weights, long numOfItems, long capacity);
};

inline long &DpTableElement(KnapsackInfo &knapsack, long i, long j) {
    return knapsack.dpTable[i * (knapsack.capacity + 1) + j];
}

inline int &DpTableElementVisited(KnapsackInfo &knapsack, long i, long j) {
    return knapsack.visited[i * (knapsack.capacity + 1) + j];
}

// r is the row number in the dpTable, from 0 to n
inline long ItemValue(const KnapsackInfo &knapsack, long r) {
    return knapsack.values[r - 1];
}

// r is the row number in the dpTable, from 0 to n
inline long ItemWeight(const KnapsackInfo &knapsack, long r) {
    return knapsack.weights[r - 1];
}

void PrintKnapsack(KnapsackInfo &knapsack, long row, long col);

long SolveKnapsackNoMem(KnapsackInfo &knapsack, long n, long cap);

long SolveKnapsackMem(KnapsackInfo &knapsack, long n, long cap);

long SolveKnapsackTabulation(KnapsackInfo &knapsack, long n, long cap);


#endif
