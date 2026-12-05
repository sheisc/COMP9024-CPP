#include <algorithm>  // std::stable_sort()
#include <cassert>    // assert()
#include <cstdio>     // printf(), snprintf()
#include <cstdlib>    // system()
#include <fstream>    // std::ofstream
#include <iostream>   // std::cout
#include "Graph.hpp"
#include "DisjointSets.hpp"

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
                        const std::vector<GraphEdge> &mstEdges,
                        long edgesAdded) const {
    char seq[32];
    std::snprintf(seq, sizeof(seq), "_%04ld", seqNo);
    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    ToDot(dotFileName, graphName, isDirected, true, visited, mstEdges, edgesAdded, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    // flush our own output before the child process writes to stdout
    std::cout.flush();
    // Execute the command in a child process (fork() + exec() on Linux)
    int ret = std::system(command.c_str());
    (void) ret;
}

// FIXME:
static bool isEdgeInMst(long u, long v, const std::vector<GraphEdge> &mstEdges, long edgesAdded) {
    for (long i = 0; i < edgesAdded; i++) {
        // undirected edge:  u --> v,  v --> u
        if ((u == mstEdges[i].u && v == mstEdges[i].v) || (v == mstEdges[i].u && u == mstEdges[i].v)) {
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
                  const std::vector<int> *visited,
                  const std::vector<GraphEdge> &mstEdges,
                  long edgesAdded,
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
                if (val) {
                    dotFile << "\"Node " << nodes[u].name << "\" " << edgeConnectorStr
                            << " {\"Node " << nodes[v].name << "\"}";
                    if (displayLabel) {
                        dotFile << " [label=\"" << val << "\"]";
                    }
                    // FIXME:
                    if (isEdgeInMst(u, v, mstEdges, edgesAdded)) {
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
            if (displayVisited && visited && (*visited)[i]) {
                dotFile << "\"Node " << nodes[i].name << "\" [color=red]\n";
            } else {
                dotFile << "\"Node " << nodes[i].name << "\"\n";
            }
        }
        dotFile << "}\n";
        // dotFile is closed automatically (RAII)
    }
}

static long imgCount = 0;

void Graph::KruskalMST() {
    assert(!isDirected);

    std::vector<GraphEdge> allEdges;
    // mstEdges has n slots (an MST of n nodes has at most n - 1 edges)
    std::vector<GraphEdge> mstEdges(static_cast<std::size_t>(n));

    for (long u = 0; u < n; u++) {
        for (long v = u; v < n; v++) {
            // FIXME:
            if (MatrixElement(u, v) != 0) {
                allEdges.push_back(GraphEdge{u, v, MatrixElement(u, v)});
            }
        }
    }
    long edgeCount = static_cast<long>(allEdges.size());
    if (edgeCount == 0) {
        return;
    }

    DisjointSets djs(n);

    long edgesAdded = 0;

    // sort the edges in non-decreasing order of their weights
    std::stable_sort(allEdges.begin(), allEdges.end(),
                     [](const GraphEdge &a, const GraphEdge &b) {
                         return a.weight < b.weight;
                     });
    GenOneImage("KruskalMST", "images/KruskalMST",
                imgCount, nullptr, mstEdges, edgesAdded);
    imgCount++;
    for (long i = 0; i < edgeCount; i++) {
        long uRep = djs.Find(allEdges[i].u);
        long vRep = djs.Find(allEdges[i].v);

        std::cout << "============================================== Step " << (i + 1)
                  << " ==============================================\n\n";
        std::cout << "\tAdd: " << nodes[allEdges[i].u].name << " -- " << nodes[allEdges[i].v].name << "\n\n";

        mstEdges[edgesAdded] = allEdges[i];

        GenOneImage("KruskalMST", "images/KruskalMST",
                    imgCount, nullptr, mstEdges, edgesAdded + 1);
        imgCount++;
        if (uRep != vRep) {
            djs.Union(uRep, vRep);
            edgesAdded++;
        } else {
            std::cout << "Cycle detected.\n";
        }
    }
    // djs, allEdges and mstEdges are released automatically (RAII)
}
