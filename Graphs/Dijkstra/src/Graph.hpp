#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <string>
#include <vector>
#include <climits>  // LONG_MAX

// INFINITY_VALUE must align with the type of AdjMatrixElementTy
constexpr long INFINITY_VALUE = LONG_MAX;

// Also see INFINITY_VALUE

using AdjMatrixElementTy = long;

constexpr AdjMatrixElementTy CONNECTED = 1;

// Storing information of a graph node
struct GraphNode {
    std::string name;
};

class Graph {
public:
    // Create a graph which can contain n nodes (CreateGraph() in C)
    Graph(long n, bool isDirected);
    // The heap space is released by the destructors of std::vector (ReleaseGraph() in C)

    void AddUndirectedEdge(long u, long v, AdjMatrixElementTy val);

    void AddDirectedEdge(long u, long v, AdjMatrixElementTy val);

    void AddEdge(long u, long v, AdjMatrixElementTy val);

    void AddNode(long u, const std::string &name);

    void PrintGraph() const;

    void Dijkstra(long startNodeId);

    void Graph2Dot(const std::string &filePath,
                   const std::string &graphName,
                   bool isDirectedGraph,
                   bool displayLabel,
                   const std::vector<int> *visited,
                   bool displayVisited) const;

    // Based on Graph2Dot()
    void GenOneImage(const std::string &graphName, const std::string &fileName, long seqNo,
                     const std::vector<int> *visited) const;

private:
    std::string GenerateDistanceStr(long u) const;

    void PrintTableLine() const;

    void PrintDistancesAndVisited(const std::vector<AdjMatrixElementTy> &dist, const std::vector<int> &visited,
                                  const long *preNodeIds) const;

    bool IsLegalNodeNum(long u) const {
        return (u >= 0) && (u < n);
    }

    // 0 <= u < n,  0 <= v < n
    // ELement(u, v) is (n * u + v) elements away from Element(0, 0)
    AdjMatrixElementTy &MatrixElement(long u, long v) {
        return adjMatrix[n * u + v];
    }
    AdjMatrixElementTy MatrixElement(long u, long v) const {
        return adjMatrix[n * u + v];
    }

    /*
       Memory Layout:
                          -----------------------------------------------------------
        adjMatrix ---->   Element(0, 0),   Element(0, 1),    ...,       Element(0, n-1),     // each row has n elements
                          Element(1, 0),   Element(1, 1),    ...,       Element(1, n-1),

                          .....                            Element(u, v)     ...             // (n * u + v) elements away from Element(0, 0)

                          Element(n-1, 0), Element(n-1, 1),  ...,       Element(n-1, n-1)
                          -----------------------------------------------------------
                                      Adjacency Matrix on Heap (std::vector)

     */
    std::vector<AdjMatrixElementTy> adjMatrix;
    /*
       Memory Layout
                        ---------------------------
                        nodes[n-1]


                        nodes[1]
       nodes ----->     nodes[0]
                       ----------------------------
                        GraphNode[n] on Heap (std::vector)
     */
    std::vector<GraphNode> nodes;
    // number of nodes
    long n;
    // whether it is a directed graph
    bool isDirected;
    /*
        Added for Dijkstra

        Memory Layout
                        ---------------------------
                            distances[n-1]


                            distances[1]
        distances ----->    distances[0]
                       ----------------------------
                              on Heap (std::vector)
     */
    std::vector<AdjMatrixElementTy> distances;
};

#endif
