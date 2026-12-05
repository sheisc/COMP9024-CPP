#include <cstdio>     // printf(), fopen()
#include <cstdlib>    // system()
#include <cassert>    // assert()
#include <climits>    // LONG_MAX, INT_MAX
#include "Graph.hpp"

/*
    Create a graph which can contain n nodes
 */
Graph::Graph(long n, bool isDirected)
    : adjMatrix((assert(n > 0), n * n), 0), nodes(n), n(n), isDirected(isDirected),
      distances(n, 0) {
}

bool Graph::IsLegalNodeNum(long u) const {
    return (u >= 0) && (u < n);
}

/*
    Add an undirected edge between u and v
 */

void Graph::AddUndirectedEdge(long u, long v, AdjMatrixElementTy val) {
    if (IsLegalNodeNum(u) && IsLegalNodeNum(v)) {
        MatrixElement(u, v) = val;
        MatrixElement(v, u) = val;
    }
}

/*
    Add a directed edge from u to v
 */
void Graph::AddDirectedEdge(long u, long v, AdjMatrixElementTy val) {
    if (IsLegalNodeNum(u) && IsLegalNodeNum(v)) {
        MatrixElement(u, v) = val;
    }
}

/*
    Add a directed edge from u to v, or an undirected edge between u and v
 */
void Graph::AddEdge(long u, long v, AdjMatrixElementTy val) {
    if (isDirected) {
        AddDirectedEdge(u, v, val);
    } else {
        AddUndirectedEdge(u, v, val);
    }

}

void Graph::AddNode(long u, const std::string &name) {
    if (IsLegalNodeNum(u)) {
        nodes[u].name = name;
    }
}

// for debugging
void Graph::PrintGraph() const {
    std::printf("**********  The Adjacency Matrix ************* \n");
    for (long u = 0; u < n; u++) {
        for (long v = 0; v < n; v++) {
            std::printf("%ld ", static_cast<long>(MatrixElement(u, v)));
        }
        std::printf("\n");
    }
    std::printf("\n****** Graph Nodes ********\n");
    for (long u = 0; u < n; u++) {
        std::printf("Graph Node %ld: %s\n", u, nodes[u].name.c_str());
    }
    std::printf("\n");
}

void Graph::GenOneImage(const std::string &graphName, const std::string &fileName,
                        long seqNo, const std::vector<int> &visited) const {
    char suffix[32] = {0};
    std::snprintf(suffix, sizeof(suffix), "_%04ld", seqNo);

    std::string dotFileName = fileName + suffix + ".dot";
    std::string pngFileName = fileName + suffix + ".png";

    Graph2Dot(dotFileName, graphName, isDirected, true, &visited, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    // Execute the command in a child process (fork() + exec() on Linux)
    std::system(command.c_str());

}

std::string Graph::GenerateDistanceStr(long u) const {
    if (distances[u] == INFINITY_VALUE) {
        return "INF";
    } else {
        return std::to_string(static_cast<long>(distances[u]));
    }
}

/*
    Dot Files

1.  Directed graph with labels

    digraph ShortestGraph {
    "3" -> {"0"} [label="4"]
    "3" -> {"4"} [label="2"]
    "0" -> {"2"} [label="3"]
    "0" -> {"4"} [label="4"]
    "4" -> {"2"} [label="4"]
    "4" -> {"6"} [label="5"]
    "2" -> {"5"} [label="5"]
    "1" -> {"2"} [label="2"]
    "1" -> {"5"} [label="2"]
    "6" -> {"5"} [label="5"]
    "6" -> {"7"} [label="3"]
    }

2. Undirected graph without labels

    graph DfsGraph {
    "3" -- {"0"}
    "0" -- {"2"}
    "0" -- {"4"}
    "4" -- {"2"}
    "2" -- {"5"}
    "2" -- {"1"}
    "2" -- {"6"}
    "1" -- {"5"}
    "6" -- {"7"}
    }

3.  Once we get a dot file, we can convert it into a png file.

$ dot -T png images/RecursiveDFS_0000.dot -o images/RecursiveDFS_0000.png

 */

void Graph::Graph2Dot(const std::string &filePath,
                      const std::string &graphName,
                      bool isDirectedGraph,
                      bool displayLabel,
                      const std::vector<int> *visited,
                      bool displayVisited) const {
    FILE *dotFile = std::fopen(filePath.c_str(), "w");
    /*
        FIXME:  check sanity of the parameters.
     */
    if (dotFile) {
        const char *edgeConnectorStr = "";
        if (isDirectedGraph) {
            edgeConnectorStr = "->";
            std::fprintf(dotFile, "digraph %s {\n", graphName.c_str());
        } else {
            edgeConnectorStr = "--";
            std::fprintf(dotFile, "graph %s {\n", graphName.c_str());
        }

        for (long u = 0; u < n; u++) {
            long vStart = u;
            if (isDirectedGraph) {
                vStart = 0;
            }
            for (long v = vStart; v < n; v++) {
                long val = MatrixElement(u, v);

                std::string uDistance = GenerateDistanceStr(u);
                std::string vDistance = GenerateDistanceStr(v);

                if (val) {
                    std::fprintf(dotFile, "\"Node %s:%s\" %s {\"Node %s:%s\"}",
                                 nodes[u].name.c_str(), uDistance.c_str(),
                                 edgeConnectorStr,
                                 nodes[v].name.c_str(), vDistance.c_str());
                    if (displayLabel) {
                        std::fprintf(dotFile, " [label=\"%ld\"]", val);
                    }
                    std::fprintf(dotFile, "\n");
                }
            }
        }
        /*
        "0" [color=red]
         */
        for (long i = 0; i < n; i++) {
            std::string iDistance = GenerateDistanceStr(i);
            if (displayVisited && visited && (*visited)[i]) {
                std::fprintf(dotFile, "\"Node %s:%s\" [color=red]\n", nodes[i].name.c_str(), iDistance.c_str());
            } else {
                std::fprintf(dotFile, "\"Node %s:%s\"\n", nodes[i].name.c_str(), iDistance.c_str());
            }
        }
        std::fprintf(dotFile, "}\n");
        std::fclose(dotFile);
    }
}

static long getNodeIdWithMinDistance(const std::vector<AdjMatrixElementTy> &distances,
                                     const std::vector<int> &visited, long n) {
    AdjMatrixElementTy min = INFINITY_VALUE;
    long minIndex = -1;
    for (long u = 0; u < n; u++) {
        if (!visited[u] && distances[u] <= min) {
            min = distances[u];
            minIndex = u;
        }
    }
    assert(minIndex != -1);
    return minIndex;
}

void Graph::PrintTableLine() const {
    std::printf("\t-----------");
    for (long i = 0; i < n; i++) {
        std::printf("---------");
    }
    std::printf("\n");
}

void Graph::PrintDistancesAndVisited(const std::vector<AdjMatrixElementTy> &distances,
                                     const std::vector<int> &visited,
                                     const std::vector<long> *preNodeIds) const {
    PrintTableLine();

    std::printf("\tnode id:   ");
    for (long i = 0; i < n; i++) {
        std::printf("%9ld", i);
    }
    std::printf("\n");

    PrintTableLine();

    std::printf("\tdistances: ");
    for (long i = 0; i < n; i++) {
        if (distances[i] == INFINITY_VALUE) {
            std::printf("%9s", "INF");
        } else {
            std::printf("%9ld", static_cast<long>(distances[i]));
        }
    }
    std::printf("\n");

    std::printf("\tvisited:   ");
    for (long i = 0; i < n; i++) {
        std::printf("%9d", visited[i]);
    }
    std::printf("\n");

    if (preNodeIds) {
        std::printf("\tpreNodeIds:");
        for (long i = 0; i < n; i++) {
            std::printf("%9ld", (*preNodeIds)[i]);
        }
    }

    std::printf("\n");

    PrintTableLine();

    std::printf("\n");
}

void Graph::Dijkstra(long startNodeId) {
    assert(IsLegalNodeNum(startNodeId));

    std::vector<int> visited(n, 0);

    static long cnt = 0;

    //
    for (long i = 0; i < n; i++) {
        distances[i] = INFINITY_VALUE;
    }

    GenOneImage("Dijkstra", "images/Dijkstra", cnt, visited);
    //
    distances[startNodeId] = 0;
    // Find the shortest distances
    for (long i = 0; i < n; i++) {
        std::printf("============================================== Step %ld ==============================================\n\n", i+1);
        long u = getNodeIdWithMinDistance(distances, visited, n);
        PrintDistancesAndVisited(distances, visited, nullptr);

        visited[u] = 1;
        std::printf("Node %ld is selected\n\n", u);

        cnt++;
        GenOneImage("Dijkstra", "images/Dijkstra", cnt, visited);

        bool changed = false;
        for (long v = 0; v < n; v++) {
            if (!visited[v] && MatrixElement(u, v) != 0 && distances[u] != INFINITY_VALUE) {
                if (distances[u] + MatrixElement(u, v) < distances[v]) {
                    std::printf("Updating distances[%ld]: %ld --> ... --> %ld --> %ld; distance from %ld to %ld is %ld\n\n", v,
                                startNodeId, u, v, u, v, static_cast<long>(MatrixElement(u, v)));
                    distances[v] = distances[u] + MatrixElement(u, v);
                    changed = true;
                }
            }
        }
        if (changed) {
            cnt++;
            GenOneImage("Dijkstra", "images/Dijkstra", cnt, visited);
        }
        PrintDistancesAndVisited(distances, visited, nullptr);
    }
    // Output the shortest distances
    for (long v = 0; v < n; v++) {
        if (distances[v] == INFINITY_VALUE) {
            std::printf("Shortest path from node %s to node %s: INF \n",
                        nodes[startNodeId].name.c_str(),
                        nodes[v].name.c_str());
        } else {
            std::printf("Shortest path from node %s to node %s: %ld\n",
                        nodes[startNodeId].name.c_str(),
                        nodes[v].name.c_str(),
                        static_cast<long>(distances[v]));
        }
    }
}

#if 0
/*
    Please complete the code in Q1-Q5.

    Q1:  test whether u and v are the same node or not
    Q2:  get v's predecessor and save the predecessor's node id in v
    Q3:  get the name of node nid (as a C string)
    Q4:  set node startNodeId to be the predecessor of itself
    Q5:  set node u to be the predecessor of node v
 */

/*
    Display the path from u to v.
 */
void Graph::DisplayPath(const std::vector<long> &preNodeIds, long u, long v) const {
    Stack stack;
    stack.Push(v);
    while (______Q1______) {
        ______Q2______;
        stack.Push(v);
    }
    std::printf("\t");
    while (!stack.IsEmpty()) {
        STACK_ITEM_T nid = stack.Pop();
        std::printf("%s",  ______Q3______);
        if (!stack.IsEmpty()) {
            std::printf(" --> ");
        }
    }
    std::printf("\n");
    // The stack is released by its destructor (RAII).
}

constexpr long NO_PRE_NODE = -1;

void Graph::Dijkstra2(long startNodeId) {
    assert(IsLegalNodeNum(startNodeId));

    std::vector<int> visited(n, 0);
    std::vector<long> preNodeIds(n, NO_PRE_NODE);

    static long cnt = 0;

    //
    for (long i = 0; i < n; i++) {
        distances[i] = INFINITY_VALUE;
    }
    GenOneImage("Dijkstra2", "images/Dijkstra2", cnt, visited);
    //
    distances[startNodeId] = 0;
    ______Q4______;

    for (long i = 0; i < n; i++) {
        long u = getNodeIdWithMinDistance(distances, visited, n);
        visited[u] = 1;

        cnt++;
        GenOneImage("Dijkstra2", "images/Dijkstra2", cnt, visited);

        for (long v = 0; v < n; v++) {
            if (!visited[v] && MatrixElement(u, v) != 0 && distances[u] != INFINITY_VALUE) {
                if (distances[u] + MatrixElement(u, v) < distances[v]) {
                    distances[v] = distances[u] + MatrixElement(u, v);
                    ______Q5______;
                }
            }
        }
    }

    for (long v = 0; v < n; v++) {
        if (distances[v] == INFINITY_VALUE) {
            std::printf("Shortest path from node %s to node %s: INF \n",
                        nodes[startNodeId].name.c_str(),
                        nodes[v].name.c_str());
        } else {
            std::printf("Shortest path from node %s to node %s: %ld\n",
                        nodes[startNodeId].name.c_str(),
                        nodes[v].name.c_str(),
                        static_cast<long>(distances[v]));
            DisplayPath(preNodeIds, startNodeId, v);
        }
    }
}

#endif
