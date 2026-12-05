#include <cstdio>
#include <cstdlib>
#include <fstream>
#include "DisjointSets.hpp"

/*
    Union(0, 2);

    Union(4, 2);

    Union(3, 1);

       2              1
      /  \           /
     0    4         3
 */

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
DJSET_INT_T DisjointSets::Find(DJSET_INT_T i) {
    if (parents[i] == i) {
        return i;
    } else {
        DJSET_INT_T rep = Find(parents[i]);
        // path compression
        parents[i] = rep;
        return rep;
    }
}

/*
    If x and y are in two disjoint sets,
        merge the two disjoint sets into one.
 */
void DisjointSets::Union(DJSET_INT_T x, DJSET_INT_T y) {
    DJSET_INT_T xRep = Find(x);
    DJSET_INT_T yRep = Find(y);

    if (xRep == yRep) {
        return;
    }

    if (ranks[xRep] < ranks[yRep]) {
        parents[xRep] = yRep;
    } else if (ranks[xRep] > ranks[yRep]) {
        parents[yRep] = xRep;
    } else {
        parents[xRep] = yRep;
        ranks[yRep]++;
    }
}

static long imgCount;

void DisjointSets::Display() {
    GenOneImage("DisjointSets", "images/DisjointSets", imgCount);
    imgCount++;
}


////////////////////////////// ToDot (for visualizing the algorithm) ///////////////////////////////////////
/*
    Dot Files
 */
void DisjointSets::ToDot(const std::string &filePath,
                         const std::string &graphName,
                         bool displayVisited) const {
    (void) displayVisited;

    std::FILE *dotFile = std::fopen(filePath.c_str(), "w");
    if (dotFile) {
        std::fprintf(dotFile, "digraph %s {\n", graphName.c_str());
        //fprintf(dotFile, "rankdir=\"LR\";\n");

        DJSET_INT_T i = 0;

        while (i < n) {
            if (parents[i] != i) {
                // one edge
                std::fprintf(dotFile,
                             "\"%p\" -> \"%p\" \n",
                             static_cast<const void *>(&parents[i]),
                             static_cast<const void *>(&parents[parents[i]]));
            }
            // one node
            std::fprintf(dotFile,
                         "\"%p\" [label=\"i=%ld_r=%ld\"] [shape=box]\n",
                         static_cast<const void *>(&parents[i]),
                         static_cast<long>(i),
                         static_cast<long>(ranks[i]));
            i++;
        }
        std::fprintf(dotFile, "}\n");
        std::fclose(dotFile);
    }
}

void DisjointSets::GenOneImage(const std::string &graphName,
                               const std::string &fileName,
                               long seqNo) const {
    char seq[32];
    std::snprintf(seq, sizeof(seq), "_%04ld", seqNo);
    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    ToDot(dotFileName, graphName, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //std::printf("%s\n", command.c_str());

    // Execute the command in a child process (fork() + exec() on Linux)
    int ret = std::system(command.c_str());
    (void) ret;
}
