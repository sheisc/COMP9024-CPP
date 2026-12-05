#ifndef DISJOINT_SETS_HPP
#define DISJOINT_SETS_HPP

#include <string>
#include <vector>

// See AdjMatrixElementTy in Graph.hpp
using DJSET_INT_T = long;

/*
    C -> C++ mapping:
        CreateDisjointSets()      ->  DisjointSets::DisjointSets() (constructor)
        ReleaseDisjointSets()     ->  DisjointSets::~DisjointSets() (automatic, RAII)
        DisjointSetsFind()        ->  DisjointSets::Find()
        DisjointSetsUnion()       ->  DisjointSets::Union()
        DisplayDisjointSets()     ->  DisjointSets::Display()
        DisjointSets2Dot()        ->  DisjointSets::ToDot()
        DisjointSetsGenOneImage() ->  DisjointSets::GenOneImage()
 */
class DisjointSets {
public:
    // Create disjoint sets which contain n node ids
    explicit DisjointSets(DJSET_INT_T n);

    // Return the representative of the set containing i
    DJSET_INT_T Find(DJSET_INT_T i);

    /*
        If x and y are in two disjoint sets,
            merge the two sets
     */
    void Union(DJSET_INT_T x, DJSET_INT_T y);

    void Display();

    void ToDot(const std::string &filePath,
               const std::string &graphName,
               bool displayVisited) const;

    void GenOneImage(const std::string &graphName,
                     const std::string &fileName,
                     long seqNo) const;

private:
    /*
        If parents[i] == i,
            node i is the representative of a disjoint set.

        node parents[i] is the parent of node i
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
};

#endif
