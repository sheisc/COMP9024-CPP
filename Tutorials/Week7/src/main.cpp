#include <cstdio>     // printf()
#include <cstdlib>    // system()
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
        {3, 0, 4},
        {3, 4, 2},
        {0, 2, 3},
        {0, 4, 4},
        {4, 2, 4},

        {4, 6, 5},
        {2, 5, 5},
        {1, 2, 2},
        {1, 5, 2},
        {6, 5, 5},
        {6, 7, 3},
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

    std::printf("Dijkstra() starting from node %ld:\n\n", u);
    graph.Dijkstra(u);

    std::printf("\n\n\nDijkstra2() starting from node %ld:\n\n", u);
    std::printf("After completing the code in Q1-Q5 (Graph.cpp), please also uncomment line %d in %s:\n\n", (__LINE__ + 1), __FILE__);
    //graph.Dijkstra2(u);

    // The graph is released automatically by its destructor (RAII).
    return 0;
}
