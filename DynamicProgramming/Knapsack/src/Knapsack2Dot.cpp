#include <cstdio>
#include <cstdlib>
#include <string>
#include "Knapsack2Dot.hpp"
#include "Knapsack.hpp"

////////////////////////////// Knapsack2Dot (for visualizing the algorithm) ///////////////////////////////////////
static bool IsInChoiceDag(KnapsackInfo &knapsack, long row, long col) {
    return DpTableElementVisited(knapsack, row, col) != 0;    
}

static void PrintHtmlTable(FILE *dotFile, KnapsackInfo &knapsack) {
    fprintf(dotFile, "<table border=\"0\" cellborder=\"1\" cellspacing=\"0\" cellpadding=\"0\"> \n");

    fprintf(dotFile, "<tr> \n");    
    fprintf(dotFile, "<td width=\"30\" height=\"30\" bgcolor=\"white\">weights</td> \n");
    fprintf(dotFile, "<td width=\"30\" height=\"30\" bgcolor=\"white\">values</td> \n");
    fprintf(dotFile, "<td width=\"30\" height=\"30\" bgcolor=\"white\">items/capacity</td> \n");

    for (long j = 0; j <= knapsack.capacity; j++) {
         fprintf(dotFile, "<td width=\"30\" height=\"30\" bgcolor=\"gray\">%ld</td> \n", j);
    }
    fprintf(dotFile, "</tr> \n");

    for (long i = 0; i <= knapsack.numOfItems; i++) {
        fprintf(dotFile, "<tr> \n");
        if (i != 0) {            
            fprintf(dotFile, "<td width=\"30\" height=\"30\" bgcolor=\"white\">%ld</td> \n", ItemWeight(knapsack, i));
            fprintf(dotFile, "<td width=\"30\" height=\"30\" bgcolor=\"white\">%ld</td> \n", ItemValue(knapsack, i));
            fprintf(dotFile, "<td width=\"30\" height=\"30\" bgcolor=\"gray\">%ld</td> \n", i);
        } else {            
            fprintf(dotFile, "<td width=\"30\" height=\"30\" bgcolor=\"white\"> </td> \n");
            fprintf(dotFile, "<td width=\"30\" height=\"30\" bgcolor=\"white\"> </td> \n");
            fprintf(dotFile, "<td width=\"30\" height=\"30\" bgcolor=\"gray\"> 0 </td> \n");
        }
        for (long j = 0; j <= knapsack.capacity; j++) {
            if (IsInChoiceDag(knapsack, i, j)) {
                fprintf(dotFile, "<td width=\"30\" height=\"30\" bgcolor=\"green\">%ld</td> \n", DpTableElement(knapsack, i, j));
            } else {
                fprintf(dotFile, "<td width=\"30\" height=\"30\" bgcolor=\"white\">%ld</td> \n", DpTableElement(knapsack, i, j));
            }            
        }
        fprintf(dotFile, "</tr> \n");
    }

    fprintf(dotFile, "</table> \n");
}


static void PrintChoiceDagInDot(FILE *dotFile, KnapsackInfo &knapsack, long row, long col) {
    if (DpTableElementVisited(knapsack, row, col)) {
        return;
    }
    DpTableElementVisited(knapsack, row, col) = 1;
    if (row == 0) {
        // leaf node 
        return;
    } else {
        if (col < ItemWeight(knapsack, row)) {
            // Add edge (row, col) --> (row - 1, col)
            if (DpTableElement(knapsack, row - 1, col) > 0) {
                fprintf(dotFile, "\"(%ld,%ld)\" -> {\"(%ld,%ld)\"} \n",
                        row, col, row - 1, col);                
            }
        } else {
            long k = col - ItemWeight(knapsack, row);
            long included = ItemValue(knapsack, row) + DpTableElement(knapsack, row - 1, k);
            long excluded = DpTableElement(knapsack, row - 1, col);
            // Add edge (row, col) --> (row, k)
            if (included >= excluded && included > 0) {
                fprintf(dotFile, "\"(%ld,%ld)\" -> {\"(%ld,%ld)\"} [label=\"%ld\"]\n",
                        row, col, row - 1, k, ItemValue(knapsack, row));
                PrintChoiceDagInDot(dotFile, knapsack, row - 1, k);                    
            }
            // Add edge (row, col) --> (row - 1, col)
            if (included <= excluded && excluded > 0) {
                fprintf(dotFile, "\"(%ld,%ld)\" -> {\"(%ld,%ld)\"} \n",
                        row, col, row - 1, col);
                PrintChoiceDagInDot(dotFile, knapsack, row - 1, col);                  
            }
        }
    }
}

/*
    Dot Files
 */
void Knapsack2Dot(const std::string &filePath, const std::string &graphName, KnapsackInfo &knapsack, long row, long col) {
    FILE *dotFile = fopen(filePath.c_str(), "w");

    if (dotFile) {
        fprintf(dotFile, "digraph %s { \n", graphName.c_str());

        // dag
        fprintf(dotFile, "rankdir=\"LR\"\n");
        for (long i = 0; i <= knapsack.numOfItems; i++) {
            for (long j = 0; j <= knapsack.capacity; j++) {
                DpTableElementVisited(knapsack, i, j) = 0;
            }
        }         
        PrintChoiceDagInDot(dotFile, knapsack, row, col);

        // table
        fprintf(dotFile, "Array [shape=none, margin=0, label=< \n");        
        PrintHtmlTable(dotFile, knapsack);
        fprintf(dotFile, "  >]; \n");

        fprintf(dotFile, "} \n");

        fclose(dotFile);
    }
}

void KnapsackGenOneImage(const std::string &graphName, const std::string &fileName, long seqNo, KnapsackInfo &knapsack, long n, long capacity) {
    char seqStr[16] = {0};
    snprintf(seqStr, sizeof(seqStr), "_%04ld", seqNo);

    std::string dotFileName = fileName + seqStr + ".dot";
    std::string pngFileName = fileName + seqStr + ".png";

    Knapsack2Dot(dotFileName, graphName, knapsack, n, capacity);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //printf("%s\n", command.c_str());

    // Execute the command in a child process (fork() + exec() on Linux)
    system(command.c_str());
}
