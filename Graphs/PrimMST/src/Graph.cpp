#include <cassert>    // assert()
#include <cstdio>     // printf(), snprintf()
#include <cstdlib>    // system()
#include <fstream>    // std::ofstream
#include <iostream>   // std::cout
#include "Graph.hpp"

// Max length of an identifier (e.g., a graph node's name)
static constexpr std::size_t MAX_ID_LEN = 127;

/*
    Create a graph which can contain n nodes
 */
Graph::Graph(long n, bool isDirected)
    : adjMatrix(static_cast<std::size_t>(n * n), 0),
      nodes(static_cast<std::size_t>(n)),
      n(n),
      isDirected(isDirected),
      distances(static_cast<std::size_t>(n)) {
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
        // same truncation as snprintf(name, MAX_ID_LEN, ...) in C
        nodes[u].name = name.substr(0, MAX_ID_LEN - 1);
    }
}

// for debugging
void Graph::Print() const {
    std::cout << "**********  The Adjacency Matrix ************* \n";
    for (long u = 0; u < n; u++) {
        for (long v = 0; v < n; v++) {
            std::cout << MatrixElement(u, v) << " ";
        }
        std::cout << "\n";
    }
    std::cout << "\n****** Graph Nodes ********\n";
    for (long u = 0; u < n; u++) {
        std::cout << "Graph Node " << u << ": " << nodes[u].name << "\n";
    }
    std::cout << "\n";
}

void Graph::GenOneImage(const std::string &graphName,
                        const std::string &fileName,
                        long seqNo,
                        const std::vector<int> *visited,
                        const std::vector<long> *parents) const {
    char seq[32];
    std::snprintf(seq, sizeof(seq), "_%04ld", seqNo);
    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    ToDot(dotFileName, graphName, isDirected, true, visited, parents, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    // flush our own output before the child process writes to stdout
    std::cout.flush();
    // Execute the command in a child process (fork() + exec() on Linux)
    int ret = std::system(command.c_str());
    (void) ret;
}

std::string Graph::GenerateDistanceStr(long u) const {
    if (distances[u] == INFINITY_VALUE) {
        return "INF";
    } else {
        return std::to_string(distances[u]);
    }
}

/*
    Dot Files
 */
void Graph::ToDot(const std::string &filePath,
                  const std::string &graphName,
                  bool isDirectedGraph,
                  bool displayLabel,
                  const std::vector<int> *visited,
                  const std::vector<long> *parents,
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
                    // FIXME:
                    if (((*parents)[v] == u || (*parents)[u] == v) && (*visited)[v] && (*visited)[u]) {
                        dotFile << "[color=red]";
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
        // dotFile is closed automatically (RAII)
    }
}

/*
    When this function returns a node id which is less than 0,
    it means the undirected graph is unconnected.
 */
static long getNodeIdWithMinDistance(const std::vector<AdjMatrixElementTy> &distances,
                                     const std::vector<int> &visited, long n) {
    AdjMatrixElementTy min = INFINITY_VALUE;
    long minIndex = -1;
    for (long u = 0; u < n; u++) {
        if (!visited[u] && distances[u] < min) {
            min = distances[u];
            minIndex = u;
        }
    }
    /*
        When minIndex is -1,  the undirected graph might be unconnected
     */
    //assert(minIndex != -1);
    return minIndex;
}

/*

    (1) The distances of paths are accumulated in Dijkstra's algorithm
    (2) Only the distances of single edges are tracked in PrimMST's algorithm

 */
int Graph::PrimMST(long startNodeId) {
    assert(IsLegalNodeNum(startNodeId));

    // visited and parents are released automatically (RAII)
    std::vector<int> visited(static_cast<std::size_t>(n), 0);
    std::vector<long> parents(static_cast<std::size_t>(n), -1);

    static long imgCnt = 0;
    //
    for (long i = 0; i < n; i++) {
        distances[i] = INFINITY_VALUE;
    }

    GenOneImage("PrimMST", "images/PrimMST", imgCnt, &visited, &parents);

    //
    distances[startNodeId] = 0;
    // Find the shortest distances
    for (long i = 0; i < n; i++) {
        std::cout << "============================================== Step " << (i + 1)
                  << " ==============================================\n\n";
        long u = getNodeIdWithMinDistance(distances, visited, n);
        if (u < 0) {
            // The undirected graph is unconnected
            return -1;
        }

        visited[u] = 1;
        std::cout << "Node " << u << " is selected\n\n";
        if (parents[u] != -1) {
            std::cout << "\tAdd: " << nodes[parents[u]].name << " -- " << nodes[u].name << "\n\n";
        }

        imgCnt++;
        GenOneImage("PrimMST", "images/PrimMST", imgCnt, &visited, &parents);

        bool changed = false;
        for (long v = 0; v < n; v++) {
            if (!visited[v] && MatrixElement(u, v) != 0 && distances[u] != INFINITY_VALUE) {
                if (MatrixElement(u, v) < distances[v]) {
                    distances[v] = MatrixElement(u, v);
                    parents[v] = u;
                    changed = true;
                }
            }
        }
        if (changed) {
            imgCnt++;
            GenOneImage("PrimMST", "images/PrimMST", imgCnt, &visited, &parents);
        }
    }
    return 0;
}
