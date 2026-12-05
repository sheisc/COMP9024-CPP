#include <cstdio>     // printf()
#include <cstdlib>    // system(), srandom()
#include <ctime>
#include <array>
#include <string>
#include <vector>
#include "Graph.hpp"


static constexpr long NUM_OF_NODES = 9;

// an edge: source node id, target node id, value of the edge
using Edge = std::array<long, 3>;

int TestTopologicalSort(const std::vector<Edge> &edges) {
    // directed graph
    printf("########################### TestTopologicalSort() ######################\n\n\n");
        
    Graph graph(NUM_OF_NODES, true);

    const char *nodeNames[NUM_OF_NODES] = {"Course 0", "Course 1", "Course 2", "Course 3", 
                        "Course 4", "Course 5", "Course 6", "Course 7", "Course 8"};
    //const char *nodeNames[NUM_OF_NODES] = {"0", "1", "2", "3", "4", "5", "6", "7", "8"};

    // Add nodes
    for (long u = 0; u < NUM_OF_NODES; u++) {
        graph.AddNode(u, nodeNames[u]);
    }

    // Add edges
    for (const Edge &e: edges) {
        graph.AddEdge(e[0], e[1], e[2]);
    }

    graph.Print();

    graph.TopologicalSort();

    // graph is released automatically when it goes out of scope (ReleaseGraph() in C)
    return 0;
}

int main() {
    // POSIX srandom()/random() are kept from the C version (seeded with the current time)
    srandom(static_cast<unsigned>(time(nullptr)));

    // create a sub-directory 'images' (if it is not present) in the current directory
    system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    system("rm -f images/*.dot images/*.png");


    // edges: source node id, target node id, value of the edge
    std::vector<Edge> edges = {
        {0, 2, CONNECTED},
        {0, 3, CONNECTED},
        {0, 4, CONNECTED},
        {1, 3, CONNECTED},
        {1, 4, CONNECTED},
        {2, 5, CONNECTED},
        {2, 6, CONNECTED},
        {3, 2, CONNECTED},
        {3, 6, CONNECTED},
        {3, 7, CONNECTED},
        {4, 7, CONNECTED},
        {4, 8, CONNECTED},
        {5, 8, CONNECTED},
        {6, 8, CONNECTED},
        {7, 8, CONNECTED},
    };    
    TestTopologicalSort(edges);

    // with cycles
    std::vector<Edge> edges2 = {
        {0, 2, CONNECTED},
        {0, 3, CONNECTED},
        {0, 4, CONNECTED},
        {1, 3, CONNECTED},
        {1, 4, CONNECTED},
        {2, 5, CONNECTED},
        {2, 6, CONNECTED},
        {3, 2, CONNECTED},
        {3, 6, CONNECTED},
        {3, 7, CONNECTED},
        {4, 8, CONNECTED},
        {5, 8, CONNECTED},
        {6, 4, CONNECTED},
        {7, 4, CONNECTED},
        {8, 7, CONNECTED},
        {8, 6, CONNECTED},
    };
    TestTopologicalSort(edges2);   
    return 0;
}
