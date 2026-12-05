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

void Graph::DisplayPath(const std::vector<long> &preds, long v) const {
    std::vector<long> path(n);
    long last = n;
    do {
        last--;
        path[last] = v;
        v = preds[v];
    } while (v != -1);

    std::printf("\t");
    for (long i = last; i < n; i++) {
        std::printf("%s", nodes[path[i]].name.c_str());
        if (i != n - 1) {
            std::printf(" --> ");
        }
    }
    std::printf("\n\n");
}


static long imgCount = 0;

/*
    If negative cycles are found,
        return true
    else
        return false
 */
bool Graph::BellmanFord(long startNodeId) {
    std::vector<long> preds(n);

    for (long i = 0; i < n; i++) {
        distances[i] = INFINITY_VALUE;
        preds[i] = -1;
    }

    distances[startNodeId] = 0;

    GenOneImage("BellmanFord", "images/BellmanFord", imgCount, nullptr);
    imgCount++;

    // checking all edges (n - 1) times
    for (long i = 0; i < n - 1; i++) {
        for (long u = 0; u < n; u++) {
            for (long v = 0; v < n; v++) {
                if (MatrixElement(u, v)) {
                    if (distances[u] != INFINITY_VALUE && distances[u] + MatrixElement(u, v) < distances[v]) {
                        distances[v] = distances[u] + MatrixElement(u, v);
                        preds[v] = u;
                    }
                }
            }
        }
        GenOneImage("BellmanFord", "images/BellmanFord", imgCount, nullptr);
        imgCount++;
    }

    // checking all edges one more time to detect negative cycles
    for (long u = 0; u < n; u++) {
        for (long v = 0; v < n; v++) {
            if (MatrixElement(u, v)) {
                if (distances[u] != INFINITY_VALUE && distances[u] + MatrixElement(u, v) < distances[v]) {
                    // for visualizing the algorithm
                    distances[v] = distances[u] + MatrixElement(u, v);
                    GenOneImage("BellmanFord", "images/BellmanFord", imgCount, nullptr);
                    imgCount++;

                    return true;  // negative cycles found
                }
            }
        }
    }

    // Output the shortest distances
    for (long v = 0; v < n; v++) {
        if (distances[v] == INFINITY_VALUE) {
            std::printf("The shortest path from node %s to node %s: INF \n",
                        nodes[startNodeId].name.c_str(),
                        nodes[v].name.c_str());
        } else {
            std::printf("The shortest path from node %s to node %s: %ld\n",
                        nodes[startNodeId].name.c_str(),
                        nodes[v].name.c_str(),
                        static_cast<long>(distances[v]));
            DisplayPath(preds, v);
        }
    }

    return false;
}
