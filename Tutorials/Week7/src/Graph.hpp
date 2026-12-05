#ifndef GRAPH_HPP
#define GRAPH_HPP
#include <climits>    // LONG_MAX
#include <string>
#include <vector>
#include "Stack.hpp"

// Also see INFINITY_VALUE
using AdjMatrixElementTy = long;

// INFINITY_VALUE must align with the type of AdjMatrixElementTy
constexpr AdjMatrixElementTy INFINITY_VALUE = LONG_MAX;

constexpr AdjMatrixElementTy CONNECTED = 1;

// Storing information of a graph node
struct GraphNode {
    std::string name;
};

class Graph {
public:
    // Create a graph which can contain n nodes
    Graph(long n, bool isDirected);

    void AddUndirectedEdge(long u, long v, AdjMatrixElementTy val);

    void AddDirectedEdge(long u, long v, AdjMatrixElementTy val);

    void AddEdge(long u, long v, AdjMatrixElementTy val);

    void AddNode(long u, const std::string &name);

    void PrintGraph() const;

    void Dijkstra(long startNodeId);

    void Dijkstra2(long startNodeId);

    void Graph2Dot(const std::string &filePath,
                   const std::string &graphName,
                   bool isDirectedGraph,
                   bool displayLabel,
                   const std::vector<int> *visited,
                   bool displayVisited) const;

    // Based on Graph2Dot()
    void GenOneImage(const std::string &graphName, const std::string &fileName,
                     long seqNo, const std::vector<int> &visited) const;

private:
    bool IsLegalNodeNum(long u) const;

    std::string GenerateDistanceStr(long u) const;

    void PrintTableLine() const;

    void PrintDistancesAndVisited(const std::vector<AdjMatrixElementTy> &distances,
                                  const std::vector<int> &visited,
                                  const std::vector<long> *preNodeIds) const;

    void DisplayPath(const std::vector<long> &preNodeIds, long u, long v) const;

    // 0 <= u < n,  0 <= v < n
    // Element(u, v) is (n * u + v) elements away from Element(0, 0)
    AdjMatrixElementTy &MatrixElement(long u, long v) { return adjMatrix[n * u + v]; }
    AdjMatrixElementTy MatrixElement(long u, long v) const { return adjMatrix[n * u + v]; }

    /*
       Memory Layout:
                          -----------------------------------------------------------
        adjMatrix  ---->  Element(0, 0),   Element(0, 1),    ...,       Element(0, n-1),     // each row has n elements
                          Element(1, 0),   Element(1, 1),    ...,       Element(1, n-1),

                          .....                            Element(u, v)     ...             // (n * u + v) elements away from Element(0, 0)

                          Element(n-1, 0), Element(n-1, 1),  ...,       Element(n-1, n-1)
                          -----------------------------------------------------------
                                      Adjacency Matrix on Heap (managed by std::vector)

     */
    std::vector<AdjMatrixElementTy> adjMatrix;
    /*
       Memory Layout
                        ---------------------------
                        nodes[n-1]


                        nodes[1]
       nodes ----->     nodes[0]
                       ----------------------------
                        GraphNode[n] on Heap (managed by std::vector)
     */
    std::vector<GraphNode> nodes;
    // number of nodes
    long n;
    // whether it is a directed graph
    bool isDirected;
    // Added for Dijkstra
    std::vector<AdjMatrixElementTy> distances;
};

#endif
