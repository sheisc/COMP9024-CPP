#include <cstdio>     // printf()
#include <cstdlib>    // system()
#include <cassert>    // assert()
#include <fstream>    // std::ofstream
#include <climits>    // LONG_MAX, INT_MAX
#include "Graph.hpp"

/*
    Create a graph which can contain n nodes
 */
Graph::Graph(long n, bool isDirected)
    : adjMatrix(n * n, 0), nodes(n), n(n), isDirected(isDirected), distances(n, 0) {
    assert(n > 0);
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

void Graph::GenOneImage(const std::string &graphName, const std::string &fileName, long seqNo,
                        const std::vector<int> *visited) const {
    char seq[32] = {0};
    std::snprintf(seq, sizeof(seq), "_%04ld", seqNo);

    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    Graph2Dot(dotFileName, graphName, isDirected, true, visited, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    // Execute the command in a child process (fork() + exec() on Linux)
    std::fflush(stdout);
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
    std::ofstream dotFile(filePath);
    /*
        FIXME:  check sanity of the parameters.
     */
    if (dotFile) {
        std::string edgeConnectorStr;
        if (isDirectedGraph) {
            edgeConnectorStr = "->";
            dotFile << "digraph " << graphName << " {\n";
        } else {
            edgeConnectorStr = "--";
            dotFile << "graph " << graphName << " {\n";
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
                    dotFile << "\"Node " << nodes[u].name << ":" << uDistance << "\" " << edgeConnectorStr
                            << " {\"Node " << nodes[v].name << ":" << vDistance << "\"}";
                    if (displayLabel) {
                        dotFile << " [label=\"" << val << "\"]";
                    }
                    dotFile << "\n";
                }
            }
        }
        /*
        "0" [color=red]
         */
        for (long i = 0; i < n; i++) {
            std::string iDistance = GenerateDistanceStr(i);
            if (displayVisited && visited && (*visited)[i]) {
                dotFile << "\"Node " << nodes[i].name << ":" << iDistance << "\" [color=red]\n";
            } else {
                dotFile << "\"Node " << nodes[i].name << ":" << iDistance << "\"\n";
            }
        }
        dotFile << "}\n";
        // dotFile is closed automatically by its destructor (RAII)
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

void Graph::PrintDistancesAndVisited(const std::vector<AdjMatrixElementTy> &dist, const std::vector<int> &visited,
                                     const long *preNodeIds) const {
    PrintTableLine();

    std::printf("\tnode id:   ");
    for (long i = 0; i < n; i++) {
        std::printf("%9ld", i);
    }
    std::printf("\n");

    PrintTableLine();

    std::printf("\tdistances: ");
    for (long i = 0; i < n; i++) {
        if (dist[i] == INFINITY_VALUE) {
            std::printf("%9s", "INF");
        } else {
            std::printf("%9ld", static_cast<long>(dist[i]));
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
            std::printf("%9ld", preNodeIds[i]);
        }
    }

    std::printf("\n");

    PrintTableLine();

    std::printf("\n");
}

static long imgCnt = 0;

void Graph::Dijkstra(long startNodeId) {
    assert(IsLegalNodeNum(startNodeId));

    std::vector<int> visited(n, 0);

    imgCnt = 0;

    //
    for (long i = 0; i < n; i++) {
        distances[i] = INFINITY_VALUE;
        visited[i] = 0;
    }

    if (isDirected) {
        GenOneImage("DijkstraDirected", "images/DijkstraDirected", imgCnt, &visited);
    } else {
        GenOneImage("DijkstraUndirected", "images/DijkstraUndirected", imgCnt, &visited);
    }
    //
    distances[startNodeId] = 0;
    // Find the shortest distances
    for (long i = 0; i < n; i++) {
        std::printf("============================================== Step %ld ==============================================\n\n", i+1);
        long u = getNodeIdWithMinDistance(distances, visited, n);
        PrintDistancesAndVisited(distances, visited, nullptr);

        visited[u] = 1;
        std::printf("Node %ld is selected\n\n", u);

        imgCnt++;

        if (isDirected) {
            GenOneImage("DijkstraDirected", "images/DijkstraDirected", imgCnt, &visited);
        } else {
            GenOneImage("DijkstraUndirected", "images/DijkstraUndirected", imgCnt, &visited);
        }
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
            imgCnt++;

            if (isDirected) {
                GenOneImage("DijkstraDirected", "images/DijkstraDirected", imgCnt, &visited);
            } else {
                GenOneImage("DijkstraUndirected", "images/DijkstraUndirected", imgCnt, &visited);
            }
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
    // visited is released by its destructor (RAII)
}
