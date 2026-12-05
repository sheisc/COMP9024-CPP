#include <cstdlib>    // system()
#include <iostream>   // std::cout
#include "Graph.hpp"

constexpr long NUM_OF_NODES = 6;

int TestTravelingSalesman(bool isDirected) {
    // Create a graph with 6 nodes
    Graph graph(NUM_OF_NODES, isDirected);
    const char *nodeNames[NUM_OF_NODES] = {"City0", "City1", "City2", "City3", "City4", "City5"};


    // Add nodes
    for (long u = 0; u < NUM_OF_NODES; u++) {
        graph.AddNode(u, nodeNames[u]);
    }
    // edges: source node id, target node id, value of the edge
    long edges[][3] = {
        {0, 1, 2},
        {0, 2, 2},
        {0, 3, 5},
        {0, 4, 9},
        {0, 5, 3},

        {1, 2, 4},
        {1, 3, 6},
        {1, 4, 7},
        {1, 5, 8},
        {2, 3, 8},

        {2, 4, 6},
        {2, 5, 3},
        {3, 4, 4},
        {3, 5, 9},
        {4, 5, 10},
    };

    // Add edges
    for (const auto &e : edges) {
        graph.AddEdge(e[0], e[1], e[2]);
    }

    graph.Print();

    // create a sub-directory 'images' (if it is not present) in the current directory
    std::system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    std::system("rm -f images/*.dot images/*.png");

    graph.TspPermute();

    graph.TspNearestNeighbour(0);

    //graph.TspNearestNeighbour(1);

    // graph is released automatically when it goes out of scope (RAII)
    return 0;
}

int main() {
    std::cout << "\n\n\n\n\n########################### TestTravelingSalesman(undirected) ######################\n\n\n";
    // undirected graph
    TestTravelingSalesman(false);
    return 0;
}
