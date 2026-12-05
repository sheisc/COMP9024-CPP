#include <cstdio>
#include <cstdlib>      // srandom(), random()
#include <ctime>        // time()
#include "Maze.hpp"

int main(int argc, char **argv, char **env) {
    srandom(static_cast<unsigned>(time(nullptr)));    // POSIX srandom()/random() kept from the C version

    // create a sub-directory 'images' (if it is not present) in the current directory
    system("mkdir -p images");

    // remove the *.dot and *.png files in the directory 'images'
    system("rm -f images/*.dot images/*.png"); 
    
    ExploreMaze();

    printf("After completing the code in Q1-Q5 (Maze.cpp), please also uncomment line %d in %s:\n\n", (__LINE__ + 1), __FILE__);
    //ExploreMazeRandomly();

    return 0;
}
