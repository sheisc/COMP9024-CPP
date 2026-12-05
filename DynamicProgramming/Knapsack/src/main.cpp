#include <cstdio>
#include <cstdlib>
#include <vector>
#include "Knapsack.hpp"
#include "Knapsack2Dot.hpp"

using KnapsackSolveFptrTy = long (*)(KnapsackInfo &knapsack, long n, long cap);

static void TestKnapsackSolver(const std::vector<long> &values, const std::vector<long> &weights, long n, long capacity, 
                              KnapsackSolveFptrTy knapsackSolve, long row, long col) {
    static long imgCount = 0;
    KnapsackInfo knapsack(values, weights, n, capacity);
    // query
    printf("\nKnapsack() = %ld \n\n", knapsackSolve(knapsack, row, col));           
    PrintKnapsack(knapsack, row, col);
    
    KnapsackGenOneImage("Knapsack", "images/Knapsack", imgCount, knapsack, row, col);
    imgCount++;
    // knapsack is released automatically when it goes out of scope (RAII)
}

int main(void) {
    // create a sub-directory 'images' (if it is not present) in the current directory
    system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    system("rm -f images/*.dot images/*.png");

    std::vector<long> values = {300, 200, 200, 500};
    std::vector<long> weights = {2, 1, 5, 3}; 

    // Subset sum
    // std::vector<long> values = {5, 7, 8, 9};
    // std::vector<long> weights = {5, 7, 8, 9};  

    long n = static_cast<long>(values.size());
    long capacity = 10;
    // 0 <= row <= n, 0 <= col <= capacity
    long row = n;
    long col = capacity;

    // Bottom up
    TestKnapsackSolver(values, weights, n, capacity, SolveKnapsackTabulation, row, col);
    // Top down
    TestKnapsackSolver(values, weights, n, capacity, SolveKnapsackMem, row, col);

    return 0;
}



