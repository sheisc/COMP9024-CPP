#include <cstdlib>
#include "SelectionSort.hpp"


int main() {
    // create a sub-directory 'images' (if it is not present) in the current directory
    std::system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    std::system("rm -f images/*.dot images/*.png");

    TestSelectionSort();
    return 0;
}
