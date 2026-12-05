#include <cstdio>     // printf()
#include <cstdlib>    // system()
#include <cassert>    // assert()
#include <fstream>    // std::ofstream
#include "Stack.hpp"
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

    // Execute the command in a child process (fork() + exec() on Linux)
    std::fflush(stdout);
    std::system(command.c_str());
}


/*
    Dot Files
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

        for (long i = 0; i < n; i++) {
            if (displayVisited && visited && (*visited)[i]) {
                if (nodes[i].onstack) {
                    dotFile << "\"" << nodes[i].name << "\" [color=red] [shape=box]\n";
                } else {
                    dotFile << "\"" << nodes[i].name << "\" [color=red]\n";
                }
            } else {
                if (nodes[i].onstack) {
                    dotFile << "\"" << nodes[i].name << "\"  [shape=box]\n";
                } else {
                    dotFile << "\"" << nodes[i].name << "\"\n";
                }
            }
        }
        dotFile << "}\n";
        // dotFile is closed automatically by its destructor (RAII)
    }
}




#if 1
static long dfsImageCnt = 0;

void Graph::DepthFirstSearch(long u, std::vector<int> &visited) {
    visited[u] = 1;
    std::printf("visiting %s\n", nodes[u].name.c_str());

    dfsImageCnt++;

    if (isDirected) {
        GenOneImage("DfsDirected", "images/DfsDirected", dfsImageCnt, &visited);
    } else {
        GenOneImage("DfsUndirected", "images/DfsUndirected", dfsImageCnt, &visited);
    }

    // recursively visit the adjacent nodes of u, if they have not been visited yet
    for (long v = 0; v < n; v++) {
        if (MatrixElement(u, v) == CONNECTED && !visited[v]) {
            DepthFirstSearch(v, visited);
        }
    }
}

void Graph::RecursiveDFS() {
    std::vector<int> visited(n, 0);

    dfsImageCnt = 0;

    if (isDirected) {
        GenOneImage("DfsDirected", "images/DfsDirected", dfsImageCnt, &visited);
    } else {
        GenOneImage("DfsUndirected", "images/DfsUndirected", dfsImageCnt, &visited);
    }

    for (long u = 0; u < n; u++) {
        if (!visited[u]) {
            DepthFirstSearch(u, visited);
        }
    }
    std::printf("\n");
}
#endif

/*
    if v is already on stack
        return the number of nodes in a cycle
    else
        return 0
 */
int Graph::GetNumOfNodesInCycle(long v, const Stack<long> &nodesOnStack) const {
    // number of node in a cycle
    int num = 0;
    // whether v is on stack
    bool isOnStack = false;
    // Get an iterator of the stack
    auto it = nodesOnStack.GetIterator();

    // visit each element
    while (it.HasNext()) {
        STACK_ITEM_T nodeId = it.NextItem();
        num++;
        if (nodeId == v) {
            isOnStack = true;
            break;
            //return num;
        }
    }
    if (!isOnStack) {
        num = 0;
    }
    std::printf("\n----- Test whether node %ld is on stack: NumOfNodesInCycle = %d -----\n", v, num);
    nodesOnStack.PrintStack();
    std::printf("------------------------------------------------------------------\n\n");
    return num;
}

//#define  STOP_DETECTION_AT_FIRST_CYCLE

static long cycles = 0;
static long imgCnt = 0;

void Graph::PrintNodesInCycle(long v, const Stack<long> &nodesOnStack) const {
    // Get an iterator of the stack
    auto it = nodesOnStack.GetIterator();

    cycles++;

    if (isDirected) {
        std::printf("\n\t\t****************** Cycle %ld detected (directed) *****************\n\t\t", cycles);
    } else {
        std::printf("\n\t\t****************** Cycle %ld detected (undirected) *****************\n\t\t", cycles);
    }
    /*
        v == 2
        Stack: 6  7  4  2  0

        Nodes in a cycle:
        6 7 4 2


     */
    nodesOnStack.PrintStack();
    std::printf("\t\tnode %ld is on stack\n", v);
    std::printf("\t\tNodes in a cycle: \n\t\t");
    // visit each element
    while (it.HasNext()) {
        STACK_ITEM_T nodeId = it.NextItem();
        std::printf("%ld ", nodeId);
        if (nodeId == v) {
            break;
        }
    }
    std::printf("\n\t\t****************************************************************\n");
}

bool Graph::DetectCycle(long u, std::vector<int> &visited, Stack<long> &nodesOnStack) {
    visited[u] = 1;
    nodes[u].onstack = true;
    // Push u onto the data stack
    nodesOnStack.Push(u);


    imgCnt++;
    if (isDirected) {
        GenOneImage("HasCycleDirected", "images/HasCycleDirected", imgCnt, &visited);
    } else {
        GenOneImage("HasCycleUndirected", "images/HasCycleUndirected", imgCnt, &visited);
    }
    bool cycleDetected = false;

    // recursively visit the adjacent nodes of u, if they have not been visited yet
    for (long v = 0; v < n; v++) {
        if (MatrixElement(u, v)) {
            if (!visited[v]) {
                if (DetectCycle(v, visited, nodesOnStack)) {
                    cycleDetected = true;
#ifdef STOP_DETECTION_AT_FIRST_CYCLE
                    break;
#endif
                }
            } else {
                if (nodes[v].onstack) {
                    int nodesInCycle = GetNumOfNodesInCycle(v, nodesOnStack);
                    if (nodesInCycle > 0) {
                        if (!isDirected) {
                            /*
                                In an undirected graph,

                                an edge 'n0 -- n2' is represented as two directed edges:

                                    n0 -> n2
                                    n2 -> n0

                                We should not treat n2 -> n0 and n0 -> n2 as a cycle in an undirected edge.
                                So we need to check it here.
                            */
                            if (nodesInCycle == 2) {
                                continue;
                            }
                        }
                        PrintNodesInCycle(v, nodesOnStack);
                        cycleDetected = true;
#ifdef  STOP_DETECTION_AT_FIRST_CYCLE
                        break;
#endif
                    }
                }
            }
        }
    }
    nodesOnStack.Pop();
    nodes[u].onstack = false;
    return cycleDetected;
}

bool Graph::HasCycle() {
    bool cyclic = false;
    std::vector<int> visited(n, 0);
    Stack<long> nodesOnStack;
    for (long v = 0; v < n; v++) {
        nodes[v].onstack = false;
    }

    imgCnt = 0;
    cycles = 0;
    if (isDirected) {
        GenOneImage("HasCycleDirected", "images/HasCycleDirected", imgCnt, &visited);
    } else {
        GenOneImage("HasCycleUndirected", "images/HasCycleUndirected", imgCnt, &visited);
    }

    for (long u = 0; u < n; u++) {
        if (!visited[u]) {
            if (DetectCycle(u, visited, nodesOnStack)) {
                cyclic = true;
#ifdef STOP_DETECTION_AT_FIRST_CYCLE
                break;
#endif
            }
        }
    }
    //assert(nodesOnStack.IsEmpty());
    // visited and nodesOnStack are released by their destructors (RAII)
    return cyclic;
}
