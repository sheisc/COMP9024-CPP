#include <cassert>    // assert()
#include <cstdio>     // printf(), snprintf()
#include <cstdlib>    // system()
#include <fstream>    // std::ofstream
#include <iostream>   // std::cout
#include <utility>    // std::swap()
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

/////////////////////////////////////  TravelingSalesman() ///////////////////////////////////////////
static long imgCount = 0;

AdjMatrixElementTy Graph::GetRouteLength(const std::vector<long> &route) const {
    AdjMatrixElementTy length = 0;

    for (long i = 0; i < n; i++) {
        long u = route[i];
        long v = route[(i+1) % n];
        long val = MatrixElement(u, v);
        if (val == 0) { // not connected
            return INFINITY_VALUE;
        } else {
            length += val;
        }
    }
    return length;
}

void Graph::PrintCurrentRoute(const std::vector<long> &route, AdjMatrixElementTy minVal) const {
    std::cout << "The length of the route is " << minVal << ": ";
    for (long i = 0; i < n; i++) {
        long u = route[i];
        std::cout << nodes[u].name << " -> ";
        if (i == n -1) {
            long v = route[(i+1) % n];
            std::cout << nodes[v].name << "\n\n";
        }
    }
}

/*
    [left, right]
 */
void Graph::PermuteAllRoutes(std::vector<long> &route, long left, long right,
                             std::vector<long> &minRoute, AdjMatrixElementTy &minVal) const {
    if (left >= right) {
        AdjMatrixElementTy length = GetRouteLength(route);
        // if (length != INFINITY_VALUE) {
        //     PrintCurrentRoute(route, length);
        // }
        if (length < minVal) {
            minVal = length;
            minRoute = route;
            PrintCurrentRoute(route, length);
            GenOneImage("TravelingSalesman", "images/TravelingSalesman", imgCount, nullptr, &route);
            imgCount++;
        }
    } else {
        for (long i = left; i <= right; i++) {
            std::swap(route[left], route[i]);
            PermuteAllRoutes(route, left + 1, right, minRoute, minVal);
            std::swap(route[left], route[i]);
        }
    }
}

void Graph::TspPermute() {
    std::vector<long> route(static_cast<std::size_t>(n));
    std::vector<long> minRoute(static_cast<std::size_t>(n));
    AdjMatrixElementTy minVal = INFINITY_VALUE;

    for (long u = 0; u < n; u++) {
        route[u] = u;
    }

    PermuteAllRoutes(route, 0, n - 1, minRoute, minVal);

    if (minVal != INFINITY_VALUE) {
        std::cout << "\n\n******** The shortest route found in TspPermute()  ************ \n\n";
        PrintCurrentRoute(minRoute, minVal);
    } else {
        std::cout << "\n\nNo route found in TspPermute().\n\n";
    }

    GenOneImage("TravelingSalesman", "images/TravelingSalesman", imgCount, nullptr, &minRoute);
    imgCount++;
    // route and minRoute are released automatically (RAII)
}

/*
    Starting from node u
 */
void Graph::TspNearestNeighbour(long u) {
    assert(IsLegalNodeNum(u));
    std::vector<long> visited(static_cast<std::size_t>(n), 0);
    std::vector<long> route(static_cast<std::size_t>(n));
    route[0] = u;
    visited[u] = 1;
    long step = 1;
    for ( ; step < n; step++) {
        AdjMatrixElementTy minDistance = INFINITY_VALUE;
        long minNodeId = -1;
        // find the nearest unvisited neighbour
        for (long v = 0; v < n; v++) {
            if (!visited[v]) {
                AdjMatrixElementTy distance = MatrixElement(u, v);
                if (distance != 0 && distance < minDistance) {
                    minNodeId = v;
                    minDistance = distance;
                }
            }
        }
        u = minNodeId;
        if (minNodeId != -1) {
            route[step] = minNodeId;
            visited[minNodeId] = 1;
        } else {
            break;
        }
    }
    if (step < n) {
        std::cout << "\n\nNo route found in TspNearestNeighbour().\n\n";
    } else {
        AdjMatrixElementTy length = GetRouteLength(route);
        std::cout << "\n\n******** The shortest route in TspNearestNeighbour(" << route[0] << ") ************ \n\n";
        PrintCurrentRoute(route, length);
        GenOneImage("TravelingSalesman", "images/TravelingSalesman", imgCount, nullptr, &route);
        imgCount++;
    }
}

///////////////////////// ToDot() ////////////////////////////////////////////////////////////////

void Graph::GenOneImage(const std::string &graphName,
                        const std::string &fileName,
                        long seqNo,
                        const std::vector<int> *visited,
                        const std::vector<long> *route) const {
    char seq[32];
    std::snprintf(seq, sizeof(seq), "_%04ld", seqNo);
    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    ToDot(dotFileName, graphName, isDirected, true, visited, true, route);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    // flush our own output before the child process writes to stdout
    std::cout.flush();
    // Execute the command in a child process (fork() + exec() on Linux)
    int ret = std::system(command.c_str());
    (void) ret;
}

// Test whether edge u-->v or v-->u is in the route[]
static bool IsInRoute(long u, long v, const std::vector<long> &route, long n, bool isDirected) {
    for (long i = 0; i < n; i++) {
        bool u2v = (route[i] == u && route[(i+1) % n] == v);
        bool v2u = (route[i] == v && route[(i+1) % n] == u);
        if (isDirected && u2v) {
            return true;
        }
        if (!isDirected && (u2v || v2u)) {
            return true;
        }
    }
    return false;
}

void Graph::ToDot(const std::string &filePath,
                  const std::string &graphName,
                  bool isDirectedGraph,
                  bool displayLabel,
                  const std::vector<int> *visited,
                  bool displayVisited,
                  const std::vector<long> *route) const {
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
                if (val) {
                    // the address of a node is used as its unique id in the dot file
                    dotFile << "\"" << static_cast<const void *>(&nodes[u]) << "\" " << edgeConnectorStr
                            << " \"" << static_cast<const void *>(&nodes[v]) << "\"";
                    if (displayLabel) {
                        dotFile << " [label=\"" << val << "\"]";
                    }
                    if (route && IsInRoute(u, v, *route, n, isDirected)) {
                        dotFile << " [color=red]";
                    }
                    dotFile << "\n";
                }
            }
        }

        for (long i = 0; i < n; i++) {
            if (displayVisited && visited && (*visited)[i]) {
                dotFile << "\"" << static_cast<const void *>(&nodes[i]) << "\" [label=\""
                        << nodes[i].name << "\"] [color=red]\n";
            } else {
                dotFile << "\"" << static_cast<const void *>(&nodes[i]) << "\" [label=\""
                        << nodes[i].name << "\"] \n";
            }
        }
        dotFile << "}\n";
        // dotFile is closed automatically (RAII)
    }
}
