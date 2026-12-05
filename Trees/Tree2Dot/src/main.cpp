#include <cstdio>
#include <cstdlib>
#include "BiTree.hpp"


int main() {
    // Create a binary tree
    BiTreeNodePtr root = CreateBinaryTree();

    // create a sub-directory 'images' (if it is not present) in the current directory
    [[maybe_unused]] int ret = system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    ret = system("rm -f images/*.dot images/*.png");
    // generate one image  
    GenOneImage(root.get(), "OurBiTree", "images/OurBiTree", 0);
    
    // Free the heap memory
    ReleaseBinaryTree(root);

    return 0;
}
