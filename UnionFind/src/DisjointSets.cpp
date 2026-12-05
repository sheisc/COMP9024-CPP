#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <string>
#include "DisjointSets.hpp"

/*
    Create disjoint sets which contain n node ids.
    At the beginning, there are n disjoint sets, where parents[i] is initialized with i.
    The rank of each disjoint set is set to be 1.
 */
DisjointSets::DisjointSets(DJSET_INT_T n): parents(n), ranks(n, 1), n(n) {
    for (DJSET_INT_T i = 0; i < n; i++) {
        parents[i] = i;
    }
}

/*
    Return the representative of the set containing node i.
 */
DJSET_INT_T DisjointSetsFind(DisjointSets &djs, DJSET_INT_T i) {
    if (djs.parents[i] == i) {
        return i;
    } else {
        DJSET_INT_T rep = DisjointSetsFind(djs, djs.parents[i]);
        // path compression
        djs.parents[i] = rep;
        return rep;
    }
}

/*
    If x and y are in two disjoint sets, 
        merge the two disjoint sets into one.
 */
void DisjointSetsUnion(DisjointSets &djs, DJSET_INT_T x, DJSET_INT_T y) {
    DJSET_INT_T xRep = DisjointSetsFind(djs, x);
    DJSET_INT_T yRep = DisjointSetsFind(djs, y);

    if (xRep == yRep) {
        return;
    }

    if (djs.ranks[xRep] < djs.ranks[yRep]) {
        djs.parents[xRep] = yRep;
    } else if (djs.ranks[xRep] > djs.ranks[yRep]) {
        djs.parents[yRep] = xRep;        
    } else {
        djs.parents[xRep] = yRep;
        djs.ranks[yRep]++;
    }
}

static long imgCount;

void DisplayDisjointSets(DisjointSets &djs) {
    DisjointSetsGenOneImage(djs, "DisjointSets", "images/DisjointSets", imgCount);
    imgCount++;    
}


////////////////////////////// DisjointSets2Dot (for visualizing the algorithm) ///////////////////////////////////////
/*
    Dot Files
 */
void DisjointSets2Dot(DisjointSets &djs,
                      const std::string &filePath,
                      const std::string &graphName,
                      bool displayVisited) {
    (void) displayVisited;

    FILE *dotFile = fopen(filePath.c_str(), "w");
    if (dotFile) {
        fprintf(dotFile, "digraph %s {\n", graphName.c_str());
        //fprintf(dotFile, "rankdir=\"LR\";\n");

        DJSET_INT_T i = 0;

        while (i < djs.n) {
            if (djs.parents[i] != i) {
                // one edge
                fprintf(dotFile, 
                        "\"%p\" -> \"%p\" \n", 
                        static_cast<void *>(&djs.parents[i]), 
                        static_cast<void *>(&djs.parents[djs.parents[i]]));
            }
            // one node
            fprintf(dotFile, 
                    "\"%p\" [label=\"i=%ld_r=%ld\"] [shape=box]\n", 
                    static_cast<void *>(&djs.parents[i]), 
                    static_cast<long>(i), 
                    static_cast<long>(djs.ranks[i]));            
            i++;
        } 
        fprintf(dotFile, "}\n");
        fclose(dotFile);
    }                
}

void DisjointSetsGenOneImage(DisjointSets &djs, 
                             const std::string &graphName, 
                             const std::string &fileName, 
                             long seqNo) {
    char seqStr[16] = {0};
    snprintf(seqStr, sizeof(seqStr), "_%04ld", seqNo);

    std::string dotFileName = fileName + seqStr + ".dot";
    std::string pngFileName = fileName + seqStr + ".png";

    DisjointSets2Dot(djs, dotFileName, graphName, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //printf("%s\n", command.c_str());
    
    // Execute the command in a child process (fork() + exec() on Linux)
    system(command.c_str()); 
}
