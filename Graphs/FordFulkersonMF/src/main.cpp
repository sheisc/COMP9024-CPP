#include <cstdlib>    // system()
#include <iostream>   // std::cout
#include "Graph.hpp"


constexpr long NUM_OF_NODES = 6;


int TestFordFulkersonMF() {
    Graph graph(NUM_OF_NODES, true);

    const char *nodeNames[NUM_OF_NODES] = {"Source", "Node1", "Node2", "Node3", "Node4", "Sink"};
    //const char *nodeNames[NUM_OF_NODES] = {"0", "1", "2", "3", "4", "5"};

    // Add nodes
    for (long u = 0; u < NUM_OF_NODES; u++) {
        graph.AddNode(u, nodeNames[u]);
    }

    // edges: source node id, target node id, value of the edge
    long edges[][3] = {
        {0, 1, 3},
        {0, 2, 7},
        {1, 3, 3},
        {1, 4, 4},
        {2, 1, 5},

        {2, 4, 3},
        {3, 4, 3},
        {3, 5, 2},
        {4, 5, 6}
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

    AdjMatrixElementTy maxFlow = graph.FordFulkersonMF(0, 5);

    std::cout << "Max flow is " << maxFlow << " \n\n";

    // graph is released automatically when it goes out of scope (RAII)
    return 0;
}

int main() {
    std::cout << "\n########################### TestFordFulkersonMF() ######################\n\n";
    TestFordFulkersonMF();

    return 0;
}
