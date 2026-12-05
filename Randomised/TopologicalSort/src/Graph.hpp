#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <string>
#include <vector>

using AdjMatrixElementTy = long;

constexpr AdjMatrixElementTy CONNECTED = 1;

// A graph represented by an adjacency matrix.
// C version: struct Graph + CreateGraph()/ReleaseGraph()/GraphAddEdge()/... 
// In C++, the constructor/destructor (RAII, std::vector) replace CreateGraph()/ReleaseGraph().
class Graph {
public:
    // Create a graph which can contain n nodes (CreateGraph())
    Graph(long n, bool isDirected);

    void AddUndirectedEdge(long u, long v, AdjMatrixElementTy val);    // GraphAddUndirectedEdge()

    void AddDirectedEdge(long u, long v, AdjMatrixElementTy val);      // GraphAddDirectedEdge()

    void AddEdge(long u, long v, AdjMatrixElementTy val);              // GraphAddEdge()

    void AddNode(long u, const std::string &name);                     // GraphAddNode()

    void Print() const;                                                // PrintGraph()

    void TopologicalSort();                                            // TopologicalSort()

    // Graph2Dot()
    void ToDot(const std::string &filePath,
               const std::string &graphName,
               bool isDirectedGraph,
               bool displayLabel,
               const int *visited,
               bool displayVisited) const;

    // Based on ToDot()   (GenOneImage())
    void GenOneImage(const std::string &graphName, const std::string &fileName, long seqNo, const int *visited) const;

private:
    // Storing information of a graph node
    struct GraphNode {
        std::string name;
        // for topological sorting
        long inDegree = 0;
    };

    bool IsLegalNodeNum(long u) const;
    long GetInDegree(long v) const;

    // 0 <= u < n,  0 <= v < n
    // ELement(u, v) is (n * u + v) elements away from Element(0, 0)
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
       nodes   ----->   nodes[0]
                       ----------------------------
                        GraphNode[n] on Heap (managed by std::vector)
     */
    std::vector<GraphNode> nodes;
    // number of nodes
    long n;
    // whether it is a directed graph
    bool isDirected;
};

#endif
