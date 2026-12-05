#include <algorithm>  // std::fill()
#include <cassert>    // assert()
#include <cstdio>     // snprintf()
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
      origMatrix(static_cast<std::size_t>(n * n), 0),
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

        OrigElement(u, v) = val;
        OrigElement(v, u) = val;
    }
}

/*
    Add a directed edge from u to v
 */
void Graph::AddDirectedEdge(long u, long v, AdjMatrixElementTy val) {
    if (IsLegalNodeNum(u) && IsLegalNodeNum(v)) {
        MatrixElement(u, v) = val;

        OrigElement(u, v) = val;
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

bool Graph::DoGetPathInDfs(long u, long source, long sink,
                           std::vector<long> &parents, std::vector<int> &visited) const {
    visited[u] = 1;
    if (u == sink) {
        return true;
    }
    for (long v = 0; v < n; v++) {
        if (!visited[v] && MatrixElement(u, v) > 0) {
            parents[v] = u;
            if (DoGetPathInDfs(v, source, sink, parents, visited)) {
                return true;
            }
        }
    }
    return false;
}

/*
    GetPathInDfs() returns true when it finds a path, otherwise it returns false.
 */
bool Graph::GetPathInDfs(long source, long sink,
                         std::vector<long> &parents, std::vector<int> &visited) const {
    std::fill(visited.begin(), visited.end(), 0);
    bool found = DoGetPathInDfs(source, source, sink, parents, visited);
    return found;
}

void Graph::PrintPath(long source, long sink, const std::vector<long> &parents,
                      AdjMatrixElementTy pathFlow) const {
    // Print the path from source to sink
    std::cout << "Path: ";
    std::vector<long> path;
    for (long v = sink; v != source; v = parents[v]) {
        path.push_back(v);
    }
    path.push_back(source);
    long len = static_cast<long>(path.size());

    for (long i = len - 1; i >= 0; i--) {
        std::cout << nodes[path[i]].name;
        if (i > 0) {
            std::cout << " -> ";
        }
    }
    std::cout << ", Flow: " << pathFlow << "\n";
}

static long imgCount = 0;

AdjMatrixElementTy Graph::FordFulkersonMF(long source, long sink) {
    // released automatically (RAII)
    std::vector<long> parents(static_cast<std::size_t>(n), -1);
    std::vector<int> visited(static_cast<std::size_t>(n), 0);
    std::vector<long> path(static_cast<std::size_t>(n), -1);

    AdjMatrixElementTy maxFlow = 0;

    long len = 0;

    GenOneImage("FordFulkersonMF", "images/FordFulkersonMF", imgCount, visited, path, 0, false);
    imgCount++;

    while (GetPathInDfs(source, sink, parents, visited)) {
        AdjMatrixElementTy pathFlow = INFINITY_VALUE;

        len = 0;
        path[len] = sink;
        len++;

        // Get the minimum capacity in the found path
        for (long v = sink; v != source; v = parents[v]) {
            long u = parents[v];

            path[len] = u;
            len++;

            if (MatrixElement(u, v) < pathFlow) {
                pathFlow = MatrixElement(u, v);
            }
        }

        GenOneImage("FordFulkersonMF", "images/FordFulkersonMF", imgCount, visited, path, len, true);
        imgCount++;

        for (long v = sink; v != source; v = parents[v]) {
            long u = parents[v];
            MatrixElement(u, v) -= pathFlow;
            MatrixElement(v, u) += pathFlow;
        }

        maxFlow += pathFlow;
        //
        PrintPath(source, sink, parents, pathFlow);

        GenOneImage("FordFulkersonMF", "images/FordFulkersonMF", imgCount, visited, path, 0, true);
        imgCount++;

        GenOneImage("FordFulkersonMF", "images/FordFulkersonMF", imgCount, visited, path, 0, false);
        imgCount++;
    }

    return maxFlow;
}

////////////////////// ToDot ////////////////////////////////////////////////

void Graph::GenOneImage(const std::string &graphName,
                        const std::string &fileName,
                        long seqNo,
                        const std::vector<int> &visited,
                        const std::vector<long> &path,
                        long len,
                        bool displayReversedEdges) const {
    char seq[32];
    std::snprintf(seq, sizeof(seq), "_%04ld", seqNo);
    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    ToDot(dotFileName, graphName, isDirected, true, visited, true, path, len, displayReversedEdges);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    // flush our own output before the child process writes to stdout
    std::cout.flush();
    // Execute the command in a child process (fork() + exec() on Linux)
    int ret = std::system(command.c_str());
    (void) ret;
}


static bool IsInPath(long u, const std::vector<long> &path, long len) {
    for (long i = 0; i < len; i++) {
        if (path[i] == u) {
            return true;
        }
    }
    return false;
}

/*
    Dot Files
 */
void Graph::ToDot(const std::string &filePath,
                  const std::string &graphName,
                  bool isDirectedGraph,
                  bool displayLabel,
                  const std::vector<int> &visited,
                  bool displayVisited,
                  const std::vector<long> &path,
                  long len,
                  bool displayReversedEdges) const {
    (void) displayLabel;
    (void) visited;
    (void) displayVisited;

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
                long origVal = OrigElement(u, v);

                if (val || origVal) {
                    if (origVal == 0 && !displayReversedEdges) {
                        continue;
                    }
                    dotFile << "\"" << nodes[u].name << "\" " << edgeConnectorStr
                            << " {\"" << nodes[v].name << "\"}";
                    if (origVal == 0) {
                        dotFile << " [label=\"0/" << val << "\"]";
                        dotFile << " [color=red] ";
                    } else {
                        dotFile << " [label=\"" << (origVal - val) << "/" << origVal << "\"]";
                        if (val == 0) {
                            dotFile << " [color=gray] ";
                        }
                    }
                    dotFile << "\n";
                }
            }
        }

        /*
        "0" [color=red]
         */
        for (long i = 0; i < n; i++) {
            // if (displayVisited && visited[i]) {
            //     dotFile << "\"" << nodes[i].name << "\" [color=red]";
            // } else {
            //     dotFile << "\"" << nodes[i].name << "\"";
            // }
            dotFile << "\"" << nodes[i].name << "\"";
            if (IsInPath(i, path, len)) {
                dotFile << " [shape=box]\n";
            } else {
                dotFile << "\n";
            }
        }
        dotFile << "}\n";
        // dotFile is closed automatically (RAII)
    }
}
