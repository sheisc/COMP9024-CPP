#include <cstdio>     // printf(), fopen()
#include <cstdlib>    // system()
#include <cassert>    // assert()
#include "Stack.hpp"
#include "Graph.hpp"

/*
    Create a graph which can contain n nodes
 */
Graph::Graph(long n, bool isDirected)
    : adjMatrix((assert(n > 0), n * n), 0), nodes(n), n(n), isDirected(isDirected) {
}

bool Graph::IsLegalNodeNum(long u) const {
    return (u >= 0) && (u < n);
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

void Graph::GenOneImage(const std::string &graphName, const std::string &fileName,
                        long seqNo, const std::vector<int> &visited) const {
    char suffix[32] = {0};
    std::snprintf(suffix, sizeof(suffix), "_%04ld", seqNo);

    std::string dotFileName = fileName + suffix + ".dot";
    std::string pngFileName = fileName + suffix + ".png";

    Graph2Dot(dotFileName, graphName, isDirected, false, &visited, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    // Execute the command in a child process (fork() + exec() on Linux)
    std::system(command.c_str());

}

#if 0
/*
    Please complete the code in Q1-Q5:

    Q1:  create a data stack
    Q2:  push u onto the data stack
    Q3:  test whether the data stack is empty
    Q4:  push v onto the data stack
    Q5:  free the heap space occupied by the data stack

  */
void Graph::NonRecursiveDFS(long u) {
    assert(IsLegalNodeNum(u));
    static long cnt = 0;

    std::vector<int> visited(n, 0);
    Stack *pStack = ______Q1______;
    assert(pStack);

    GenOneImage("dfs", "images/NonRecursiveDFS", cnt, visited);
    std::printf("\n\t\t\t\tpush %ld\n", u);
    ______Q2______;

    while (______Q3______) {
        std::printf("\n");
        pStack->PrintStack();
        STACK_ITEM_T curNodeId = pStack->Pop();
        std::printf("\t\t\t\tpop %ld\n", curNodeId);
        if (!visited[curNodeId]) {
            visited[curNodeId] = 1;
            std::printf("\t\t\t\t\t\tvisiting %s\n", nodes[curNodeId].name.c_str());

            cnt++;
            GenOneImage("dfs", "images/NonRecursiveDFS", cnt, visited);

            //for (long v = 0; v < n; v++) {
            for (long v = n - 1; v >= 0; v--) {
                if (MatrixElement(curNodeId, v) == CONNECTED && !visited[v]) {
                    ______Q4______;
                    std::printf("\t\t\t\tpush %ld\n", v);
                }
            }
        }
    }
    std::printf("\n");
    ______Q5______;
}
#endif


void Graph::DepthFirstSearch(long u, std::vector<int> &visited) {
    visited[u] = 1;
    nodes[u].onstack = true;
    std::printf("visiting %s\n", nodes[u].name.c_str());

    static long i = 0;
    i++;
    GenOneImage("dfs", "images/RecursiveDFS", i, visited);

    // recursively visit the adjacent nodes of u, if they have not been visited yet
    for (long v = 0; v < n; v++) {
        if (MatrixElement(u, v) == CONNECTED && !visited[v]) {
            DepthFirstSearch(v, visited);
        }
    }
    nodes[u].onstack = false;
}

void Graph::RecursiveDFS(long u) {
    std::vector<int> visited(n, 0);
    for (long v = 0; v < n; v++) {
        nodes[v].onstack = false;
    }
    GenOneImage("dfs", "images/RecursiveDFS", 0, visited);
    DepthFirstSearch(u, visited);
    std::printf("\n");
}


/*
    Dot Files

1.  Directed graph with labels

    digraph ShortestGraph {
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

    graph DfsGraph {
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

Week5$ dot -T png images/RecursiveDFS_0000.dot -o images/RecursiveDFS_0000.png

 */

void Graph::Graph2Dot(const std::string &filePath,
                      const std::string &graphName,
                      bool isDirectedGraph,
                      bool displayLabel,
                      const std::vector<int> *visited,
                      bool displayVisited) const {
    FILE *dotFile = std::fopen(filePath.c_str(), "w");
    /*
        FIXME:  check sanity of the parameters.
     */
    if (dotFile) {
        const char *edgeConnectorStr = "";
        if (isDirectedGraph) {
            edgeConnectorStr = "->";
            std::fprintf(dotFile, "digraph %s {\n", graphName.c_str());
        } else {
            edgeConnectorStr = "--";
            std::fprintf(dotFile, "graph %s {\n", graphName.c_str());
        }

        for (long u = 0; u < n; u++) {
            long vStart = u;
            if (isDirectedGraph) {
                vStart = 0;
            }
            for (long v = vStart; v < n; v++) {
                long val = MatrixElement(u, v);
                if (val) {
                    std::fprintf(dotFile, "\"%s\" %s {\"%s\"}",
                                 nodes[u].name.c_str(),
                                 edgeConnectorStr,
                                 nodes[v].name.c_str());
                    if (displayLabel) {
                        std::fprintf(dotFile, " [label=\"%ld\"]", val);
                    }
                    std::fprintf(dotFile, "\n");
                }
            }
        }
        /*
        "0" [color=red]
         */
        for (long i = 0; i < n; i++) {
            const char *name = nodes[i].name.c_str();
            if (displayVisited && visited && (*visited)[i]) {
                if (nodes[i].onstack) {
                    std::fprintf(dotFile, "\"%s\" [color=red] [shape=box]\n", name);
                } else {
                    std::fprintf(dotFile, "\"%s\" [color=red]\n", name);
                }
            } else {
                if (nodes[i].onstack) {
                    std::fprintf(dotFile, "\"%s\"  [shape=box]\n", name);
                } else {
                    std::fprintf(dotFile, "\"%s\"\n", name);
                }
            }
        }

        std::fprintf(dotFile, "}\n");
        std::fclose(dotFile);
    }
}
