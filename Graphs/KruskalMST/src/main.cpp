#include <cstdlib>    // system()
#include <iostream>   // std::cout
#include "Graph.hpp"
#include "DisjointSets.hpp"

constexpr long NUM_OF_NODES = 8;


int TestKruskalMST() {
    // Create an undirected graph with 8 nodes
    Graph graph(NUM_OF_NODES, false);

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
        {0, 4, 4},
        {2, 5, 1},
        {1, 2, 2},

        {1, 5, 2},
        {6, 5, 5},
        {6, 7, 3},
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

    graph.KruskalMST();

    // graph is released automatically when it goes out of scope (RAII)
    return 0;
}

int main() {
    std::cout << "\n########################### TestKruskalMST() ######################\n\n";
    TestKruskalMST();

    return 0;
}
