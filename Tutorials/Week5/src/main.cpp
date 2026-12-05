#include <cstdio>     // printf()
#include <cstdlib>    // system()
#include <iterator>   // std::size()
#include "Graph.hpp"


constexpr long NUM_OF_NODES = 8;


int main() {
    // Create a directed graph with 8 nodes
    Graph graph(NUM_OF_NODES, true);

    //const char *nodeNames[NUM_OF_NODES] = {"A", "B", "C", "D", "E", "F", "G", "H"};
    const char *nodeNames[NUM_OF_NODES] = {"0", "1", "2", "3", "4", "5", "6", "7"};

    // Add nodes
    for (long u = 0; u < NUM_OF_NODES; u++) {
        graph.AddNode(u, nodeNames[u]);
    }
    // edges: source node id, target node id, value of the edge
    long edges[][3] = {
        {3, 0, CONNECTED},
        {0, 2, CONNECTED},
        {0, 4, CONNECTED},
        {4, 2, CONNECTED},

        {2, 5, CONNECTED},
        {2, 1, CONNECTED},
        {2, 6, CONNECTED},
        {1, 5, CONNECTED},
        {6, 7, CONNECTED},
    };

    // Add edges
    for (const auto &e : edges) {
        graph.AddEdge(e[0], e[1], e[2]);
    }

    graph.PrintGraph();

    // create a sub-directory 'images' (if it is not present) in the current directory
    std::system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    std::system("rm -f images/*.dot images/*.png");

    long u = 3;

    std::printf("RecursiveDFS() starting from node %ld:\n\n", u);
    graph.RecursiveDFS(u);

    std::printf("\n\nNonRecursiveDFS() starting from node %ld:\n", u);
    std::printf("After completing the code in Q1-Q5 (Graph.cpp), please also uncomment line %d in %s:\n\n", (__LINE__ + 1), __FILE__);
    //graph.NonRecursiveDFS(u);

    // The graph is released automatically by its destructor (RAII).
    return 0;
}
