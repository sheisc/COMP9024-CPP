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
      nodes(static_cast<std::size_t>(n)),
      n(n),
      isDirected(isDirected) {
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

void Graph::GenOneImage(const std::string &graphName, const std::string &fileName,
                        long seqNo, const std::vector<int> *visited) const {
    char seq[32];
    std::snprintf(seq, sizeof(seq), "_%04ld", seqNo);
    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    ToDot(dotFileName, graphName, isDirected, false, visited, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    std::cout << command << std::endl;

    // Execute the command in a child process (fork() + exec() on Linux)
    int ret = std::system(command.c_str());
    (void) ret;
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
void Graph::ToDot(const std::string &filePath,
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
        // dotFile is closed automatically (RAII)
    }
}
