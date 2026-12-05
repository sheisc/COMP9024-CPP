#ifndef KNAPSACK2DOT_HPP
#define KNAPSACK2DOT_HPP

#include <string>
#include "Knapsack.hpp"

void Knapsack2Dot(const std::string &filePath, const std::string &graphName, KnapsackInfo &knapsack, long row, long col);
               
void KnapsackGenOneImage(const std::string &graphName, const std::string &fileName, long seqNo, KnapsackInfo &knapsack, long row, long col);

#endif
