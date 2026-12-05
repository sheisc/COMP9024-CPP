#ifndef DISJOINT_SETS_HPP
#define DISJOINT_SETS_HPP

#include <string>
#include <vector>

using DJSET_INT_T = long;

/*
    DisjointSetsUnion(djs, 0, 2);

    DisjointSetsUnion(djs, 4, 2);

    DisjointSetsUnion(djs, 3, 1);

       2              1
      /  \           /
     0    4         3
 */
struct DisjointSets {
    /*
        If parents[i] == i, 
            node i is the representative of a disjoint set.
        
        Node parents[i] is the parent of node i
     */
    std::vector<DJSET_INT_T> parents;
    /*
        When parents[i] == i,
            ranks[i] is approximately the height of the tree (representing a disjoint set).
        Due to path compression in find(), the height is not precise enough.
        That is why it is named as rank, rather than height.
     */
    std::vector<DJSET_INT_T> ranks;
    // total number of nodes
    DJSET_INT_T n;

    /*
        Create disjoint sets which contain n node ids (replaces CreateDisjointSets() in C).
        The memory is released automatically by the destructors of std::vector (RAII),
        so ReleaseDisjointSets() is not needed.
     */
    explicit DisjointSets(DJSET_INT_T n);
};

// Return the representative of the set containing i
DJSET_INT_T DisjointSetsFind(DisjointSets &djs, DJSET_INT_T i);

/*
    If x and y are in two disjoint sets, 
        merge the two sets
 */
void DisjointSetsUnion(DisjointSets &djs, DJSET_INT_T x, DJSET_INT_T y);


void DisplayDisjointSets(DisjointSets &djs);


void DisjointSets2Dot(DisjointSets &djs,
                      const std::string &filePath,
                      const std::string &graphName,
                      bool displayVisited);


void DisjointSetsGenOneImage(DisjointSets &djs, 
                             const std::string &graphName, 
                             const std::string &fileName, 
                             long seqNo);

#endif
