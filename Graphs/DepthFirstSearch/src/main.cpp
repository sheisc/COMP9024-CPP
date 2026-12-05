#include <cstdio>     // printf()
#include <cstdlib>    // system()
#include <string>
#include "Graph.hpp"



constexpr long NUM_OF_NODES = 8;


int TestDFS(bool isDirected) {
    // Create a directed graph with 8 nodes
    Graph graph(NUM_OF_NODES, isDirected);

    //const char *nodeNames[NUM_OF_NODES] = {"A", "B", "C", "D", "E", "F", "G", "H"};
    const char *nodeNames[NUM_OF_NODES] = {"0", "1", "2", "3", "4", "5", "6", "7"};

    // Add nodes
    for (long u = 0; u < NUM_OF_NODES; u++) {
        graph.AddNode(u, nodeNames[u]);
    }
    // edges: source node id, target node id, value of the edge
    long edges[][3] = {
        {0, 2, CONNECTED},
        {1, 5, CONNECTED},
        {2, 1, CONNECTED},
        {2, 4, CONNECTED},
        {2, 5, CONNECTED},
        {3, 0, CONNECTED},
        {4, 0, CONNECTED},
        {4, 7, CONNECTED},
        {6, 2, CONNECTED},
        {7, 6, CONNECTED},
    };

    // Add edges
    for (const auto &e : edges) {
        graph.AddEdge(e[0], e[1], e[2]);
    }

    graph.PrintGraph();

    // create a sub-directory 'images' (if it is not present) in the current directory
    std::system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    //std::system("rm -f images/*.dot images/*.png");

    graph.RecursiveDFS();

    // The graph is released automatically when it goes out of scope (RAII)
    return 0;
}


int main() {
    // directed graph
    std::printf("########################### TestDFS(directed) ######################\n\n\n");
    TestDFS(true);
    std::printf("\n\n\n\n\n########################### TestDFS(undirected) ######################\n\n\n");
    // undirected graph
    TestDFS(false);
    return 0;
}
