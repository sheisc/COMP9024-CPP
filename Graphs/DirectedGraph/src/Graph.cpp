#include <cstdio>     // printf()
#include <cstdlib>    // system()
#include <cassert>    // assert()
#include <fstream>    // std::ofstream
#include "Graph.hpp"

/*
    Create a graph which can contain n nodes
 */
Graph::Graph(long n, bool isDirected)
    : adjMatrix(n * n, 0), nodes(n), n(n), isDirected(isDirected) {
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

    Graph2Dot(dotFileName, graphName, isDirected, false, visited, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    std::printf("%s\n", command.c_str());

    // Execute the command in a child process (fork() + exec() on Linux)
    std::fflush(stdout);
    std::system(command.c_str());
}

/*
    Dot Files

1.  Directed graph with labels

    digraph OutDirectedGraph {    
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

    graph OutUndirectedGraph {    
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
                if (val) {
                    dotFile << "\"" << nodes[u].name << "\" " << edgeConnectorStr
                            << " {\"" << nodes[v].name << "\"}";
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
            if (displayVisited && visited && (*visited)[i]) {
                dotFile << "\"" << nodes[i].name << "\" [color=red]\n";
            } else {
                dotFile << "\"" << nodes[i].name << "\"\n";
            }
        }
        dotFile << "}\n";
        // dotFile is closed automatically by its destructor (RAII)
    }
}
