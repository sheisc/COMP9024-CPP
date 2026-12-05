#include <cstdio>     // printf(), fopen()
#include <cstdlib>    // system(), random()
#include <cassert>    // assert()
#include <string>
#include <vector>
#include "Queue.hpp"
#include "Graph.hpp"


// Max length of an identifier (e.g., a graph node's name) 
static constexpr std::size_t MAX_ID_LEN = 127;


/*
    Create a graph which can contain n nodes
 */
Graph::Graph(long n, bool isDirected): n{n}, isDirected{isDirected} {
    assert(n > 0);
    // all elements are zero-initialized
    adjMatrix.assign(n * n, 0);
    nodes.resize(n);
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
        // same as snprintf(name, MAX_ID_LEN, "%s", name) in C: at most MAX_ID_LEN - 1 characters
        nodes[u].name = name.substr(0, MAX_ID_LEN - 1);
    }
}

// for debugging
void Graph::Print() const {
    printf("**********  The Adjacency Matrix ************* \n");
    for (long u = 0; u < n; u++) {
        for (long v = 0; v < n; v++) {
            printf("%ld ", static_cast<long>(MatrixElement(u, v)));
        }
        printf("\n");
    }
    printf("\n****** Graph Nodes ********\n");
    for (long u = 0; u < n; u++) {
        printf("Graph Node %ld: %s\n", u, nodes[u].name.c_str());
    }
    printf("\n");
}

void Graph::GenOneImage(const std::string &graphName, const std::string &fileName, long seqNo, const int *visited) const {
    char suffix[32] = {0};
    snprintf(suffix, sizeof(suffix), "_%04ld", seqNo);

    std::string dotFileName = fileName + suffix + ".dot";
    std::string pngFileName = fileName + suffix + ".png";

    ToDot(dotFileName, graphName, isDirected, false, visited, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;
    
    // Execute the command in a child process (fork() + exec() on Linux)
    system(command.c_str()); 

}

/*

digraph topoSort {
"Job 0_In=0" -> {"Job 2_In=0"} [style=invis]
"Job 0_In=0" -> {"Job 3_In=0"} [style=invis]
"Job 0_In=0" -> {"Job 4_In=0"} [style=invis]
"Job 1_In=0" -> {"Job 3_In=0"} [style=invis]
"Job 1_In=0" -> {"Job 4_In=0"} [style=invis]
"Job 2_In=0" -> {"Job 5_In=0"} [style=invis]
"Job 2_In=0" -> {"Job 6_In=0"} [style=invis]
"Job 3_In=0" -> {"Job 2_In=0"} [style=invis]
"Job 3_In=0" -> {"Job 6_In=0"} [style=invis]
"Job 3_In=0" -> {"Job 7_In=0"} [style=invis]
"Job 4_In=0" -> {"Job 7_In=0"} [style=invis]
"Job 4_In=0" -> {"Job 8_In=3"} [style=invis]
"Job 5_In=0" -> {"Job 8_In=3"} 
"Job 6_In=0" -> {"Job 8_In=3"} 
"Job 7_In=0" -> {"Job 8_In=3"} 
"Job 0_In=0" [color=red]
"Job 1_In=0" [color=red]
"Job 2_In=0" [color=red]
"Job 3_In=0" [color=red]
"Job 4_In=0" [color=red]
"Job 5_In=0"
"Job 6_In=0"
"Job 7_In=0"
"Job 8_In=3"
}
 */

void Graph::ToDot(const std::string &filePath,
                  const std::string &graphName,
                  bool isDirectedGraph,
                  bool displayLabel,
                  const int *visited,
                  bool displayVisited) const {
    FILE *dotFile = fopen(filePath.c_str(), "w");
    /*
        FIXME:  check sanity of the parameters.
     */
    if (dotFile) {
        const char *edgeConnectorStr = "";
        if (isDirectedGraph) {
            edgeConnectorStr = "->";
            fprintf(dotFile, "digraph %s {\n", graphName.c_str());
        } else {
            edgeConnectorStr = "--";
            fprintf(dotFile, "graph %s {\n", graphName.c_str());
        }

        for (long u = 0; u < n; u++) {
            long vStart = u;
            if (isDirectedGraph) {
                vStart = 0;
            }
            for (long v = vStart; v < n; v++) {
                long val = MatrixElement(u, v);
                if (val) {
                    const char *edgeStyleStr = "";
                    if (visited && visited[u]) {
                        edgeStyleStr = "[style=invis]";
                    }
                    fprintf(dotFile, "\"%s_In=%ld\" %s {\"%s_In=%ld\"} %s", 
                            nodes[u].name.c_str(), nodes[u].inDegree,
                            edgeConnectorStr, 
                            nodes[v].name.c_str(), nodes[v].inDegree,
                            edgeStyleStr);
                    if (displayLabel) {
                        fprintf(dotFile, " [label=\"%ld\"]", val);
                    }
                    fprintf(dotFile, "\n"); 
                }
            }
        }
        /*
        "0" [color=red]
         */
        // if (displayVisited && visited) {
        //     for (long i = 0; i < n; i++) {
        //         if (visited[i]) {
        //             fprintf(dotFile, "\"%s\" [color=red]\n", nodes[i].name.c_str());
        //         }
        //     }
        // }
        for (long i = 0; i < n; i++) {
            if (displayVisited && visited && visited[i]) {
                fprintf(dotFile, 
                        "\"%s_In=%ld\" [color=red]\n", 
                        nodes[i].name.c_str(),
                        nodes[i].inDegree);
            } else {
                fprintf(dotFile, 
                        "\"%s_In=%ld\"\n", 
                        nodes[i].name.c_str(),
                        nodes[i].inDegree);
            }
        }                
        fprintf(dotFile, "}\n");
        fclose(dotFile);
    }                
}

static constexpr long ILLEGAL_NODE_ID = -1;

/*
    random() is the POSIX pseudo-random number generator seeded by srandom() in main(),
    exactly as in the C version (so the same seed gives the same topological order).
 */
static void EnqueueNodeIds(std::vector<long> &nodeIds, long count, Queue &queue, bool randomly) {
    if (randomly) {
        long x;
        long n = 0;
        while (n < count) {
            x = random();
            x %= count;
            // If nodeIds[x] has not been processed yet
            if (nodeIds[x] != ILLEGAL_NODE_ID) {
                queue.Enqueue(nodeIds[x]);
                nodeIds[x] = ILLEGAL_NODE_ID;
                n++;
            }
        }
    } else {
        for (long i = 0; i < count; i++) {
            queue.Enqueue(nodeIds[i]);
        }
    }
}

long Graph::GetInDegree(long v) const {
    assert(IsLegalNodeNum(v));
    long inDegree = 0;
    for (long u = 0; u < n; u++) {
        if (MatrixElement(u, v)) {
            inDegree++;            
        }
    }
    return inDegree;
}

static long topoImageCnt = 0;

void Graph::TopologicalSort() {
    std::vector<int> visited(n, 0);
    std::vector<long> nodeIds(n);

    for (long v = 0; v < n; v++) {
        nodes[v].inDegree = GetInDegree(v);
        visited[v] = 0;
    }

    topoImageCnt++;
    GenOneImage("TopologicalSort", "images/TopologicalSort", topoImageCnt, visited.data());   

    Queue queue;

    // number of nodes waiting to be enqueued
    long waitingCount = 0;    
    for (long v = 0; v < n; v++) {
        if (nodes[v].inDegree == 0) {
            // Start from the nodes that don't have any predecessor                       
            nodeIds[waitingCount] = v;
            waitingCount++;          
        }
    } 
    // enqueue node ids randomly
    EnqueueNodeIds(nodeIds, waitingCount, queue, true);

    // the number of nodes in the topological order list
    long sortedNodesCount = 0;
    while (!queue.IsEmpty()) {
        long u = queue.Dequeue();
        printf("%s\n", nodes[u].name.c_str());
        
        waitingCount = 0;
        for (long v = 0; v < n; v++) {
            if (MatrixElement(u, v)) {
                nodes[v].inDegree--;
                // When inDegrees[v] is 0, it means all its predecessors have been visited
                if (nodes[v].inDegree == 0) {                                      
                    nodeIds[waitingCount] = v;
                    waitingCount++;                 
                }
            }
        }
        // enqueue node ids randomly
        EnqueueNodeIds(nodeIds, waitingCount, queue, true);
        sortedNodesCount++;
        // Generate the image
        visited[u] = 1;
        topoImageCnt++;
        GenOneImage("TopologicalSort", "images/TopologicalSort", topoImageCnt, visited.data());        
    }
    
    if (sortedNodesCount != n) {
        printf("\n\nThe graph is cyclic.\n\n");
    } 
    // visited, nodeIds (std::vector) and queue are released automatically (RAII)
}
