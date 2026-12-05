#include <cstdio>    // printf()
#include <cstdlib>   // system()

#include "DisjointSets.hpp"

static void TestDisjointSets(void) {
    DisjointSets djs(5);
    
    DisplayDisjointSets(djs);

    DisjointSetsUnion(djs, 0, 2);
    DisplayDisjointSets(djs);

    DisjointSetsUnion(djs, 4, 2);
    DisplayDisjointSets(djs);

    DisjointSetsUnion(djs, 3, 1);
    DisplayDisjointSets(djs);

    DisjointSetsUnion(djs, 3, 4);
    DisplayDisjointSets(djs);    

    DJSET_INT_T rep = DisjointSetsFind(djs, 3);
    DisplayDisjointSets(djs);
    
    printf("DisjointSetsFind(djs, 3): %ld\n", rep);

    // djs is released automatically when it goes out of scope (RAII)
}

int main(void) {
    printf("\n########################### TestDisjointSets() ######################\n\n\n");

    TestDisjointSets();

    return 0;    
}
