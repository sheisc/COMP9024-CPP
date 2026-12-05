#include <cstdio>
#include <cstdlib>      // system()
#include "Maze.hpp"

int main() {
    // (The C version calls srandom(time(NULL)) here;
    //  in C++, the random number engine used by ExploreMazeRandomly() is seeded in Maze.cpp.)

    // create a sub-directory 'images' (if it is not present) in the current directory
    std::system("mkdir -p images");

    // remove the *.dot and *.png files in the directory 'images'
    std::system("rm -f images/*.dot images/*.png");

    ExploreMaze();

    std::printf("After completing the code in Q1-Q5 (Maze.cpp), please also uncomment line %d in %s:\n\n", (__LINE__ + 1), __FILE__);
    //ExploreMazeRandomly();

    return 0;
}
