#include <cstdio>     // printf()
#include <cstdlib>    // system()
#include <string>
#include "Graph.hpp"


constexpr long NUM_OF_NODES = 6;


int main() {
    // Create a directed graph with 5 nodes
    Graph graph(NUM_OF_NODES, true);

    //const char *nodeNames[NUM_OF_NODES] = {"A", "B", "C", "D", "E"};
    const char *nodeNames[NUM_OF_NODES] = {"0", "1", "2", "3", "4", "5"};

    // Add nodes
    for (long u = 0; u < NUM_OF_NODES; u++) {
        graph.AddNode(u, nodeNames[u]);
    }
    // edges: source node id, target node id, value of the edge
    long edges[][3] = {
        {5, 4, 15},
        {4, 3, 20},
        {3, 2, 15},
        {2, 1, 10},
        {1, 0, -100},
        {5, 0, 10},

        // Forming a negative cycle
        {0, 5, 20}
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

    long u = 5;

    std::printf("BellmanFord() starting from node %ld:\n\n", u);
    bool negCycles = graph.BellmanFord(u);
    if (negCycles) {
        std::printf("Negative cycles detected.\n");
    }

    // The graph is released automatically when it goes out of scope (RAII)
    return 0;
}
