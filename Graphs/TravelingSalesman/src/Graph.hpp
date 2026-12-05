#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <climits>
#include <string>
#include <vector>

// Also see INFINITY_VALUE
using AdjMatrixElementTy = long;

// INFINITY_VALUE must align with the type of AdjMatrixElementTy
constexpr AdjMatrixElementTy INFINITY_VALUE = LONG_MAX;

constexpr AdjMatrixElementTy CONNECTED = 1;

/*
    C -> C++ mapping:
        CreateGraph()            ->  Graph::Graph() (constructor)
        ReleaseGraph()           ->  Graph::~Graph() (automatic, RAII)
        GraphAddUndirectedEdge() ->  Graph::AddUndirectedEdge()
        GraphAddDirectedEdge()   ->  Graph::AddDirectedEdge()
        GraphAddEdge()           ->  Graph::AddEdge()
        GraphAddNode()           ->  Graph::AddNode()
        PrintGraph()             ->  Graph::Print()
        Graph2Dot()              ->  Graph::ToDot()
        GenOneImage()            ->  Graph::GenOneImage()
        TspPermute()             ->  Graph::TspPermute()
        TspNearestNeighbour()    ->  Graph::TspNearestNeighbour()
 */
class Graph {
public:
    // Create a graph which can contain n nodes
    Graph(long n, bool isDirected);

    void AddUndirectedEdge(long u, long v, AdjMatrixElementTy val);

    void AddDirectedEdge(long u, long v, AdjMatrixElementTy val);

    void AddEdge(long u, long v, AdjMatrixElementTy val);

    void AddNode(long u, const std::string &name);

    void Print() const;

    void ToDot(const std::string &filePath,
               const std::string &graphName,
               bool isDirectedGraph,
               bool displayLabel,
               const std::vector<int> *visited,
               bool displayVisited,
               const std::vector<long> *route) const;

    void TspPermute();

    void TspNearestNeighbour(long u);

    // Based on ToDot()
    void GenOneImage(const std::string &graphName,
                     const std::string &fileName,
                     long seqNo,
                     const std::vector<int> *visited,
                     const std::vector<long> *route) const;

private:
    // Storing information of a graph node
    struct GraphNode {
        std::string name;
    };

    AdjMatrixElementTy GetRouteLength(const std::vector<long> &route) const;

    void PrintCurrentRoute(const std::vector<long> &route, AdjMatrixElementTy minVal) const;

    void PermuteAllRoutes(std::vector<long> &route, long left, long right,
                          std::vector<long> &minRoute, AdjMatrixElementTy &minVal) const;

    bool IsLegalNodeNum(long u) const {
        return (u >= 0) && (u < n);
    }

    // 0 <= u < n,  0 <= v < n
    // Element(u, v) is (n * u + v) elements away from Element(0, 0)
    AdjMatrixElementTy &MatrixElement(long u, long v) {
        return adjMatrix[n * u + v];
    }
    AdjMatrixElementTy MatrixElement(long u, long v) const {
        return adjMatrix[n * u + v];
    }

    /*
        Memory Layout:
                          -----------------------------------------------------------
        adjMatrix  ---->  Element(0, 0),   Element(0, 1),    ...,       Element(0, n-1),     // each row has n elements
                          Element(1, 0),   Element(1, 1),    ...,       Element(1, n-1),

                          .....                            Element(u, v)     ...             // (n * u + v) elements away from Element(0, 0)

                          Element(n-1, 0), Element(n-1, 1),  ...,       Element(n-1, n-1)
                          -----------------------------------------------------------
                                      Adjacency Matrix on Heap (owned by std::vector)
     */
    std::vector<AdjMatrixElementTy> adjMatrix;
    // nodes[0], nodes[1], ..., nodes[n-1] on Heap (owned by std::vector)
    std::vector<GraphNode> nodes;
    // number of nodes
    long n;
    // whether it is a directed graph
    bool isDirected;
    /*
        Added for Dijkstra

        distances[0], distances[1], ..., distances[n-1] on Heap (owned by std::vector)
     */
    std::vector<AdjMatrixElementTy> distances;
};

#endif
