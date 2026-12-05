#include <cstdio>
#include <cstdlib>
#include <string>
#include "HeapSort.hpp"
#include "Heap2Dot.hpp"

/*
    The address of each element (ptr + i) is used as the unique node name in the dot file.
    We use C stdio (fprintf with %p) here, just like the C version.
 */
static void PrintOneNode(FILE *dotFile, const ArrayElementTy *ptr, long i, long root) {
    if (i == root) {
        std::fprintf(dotFile, "\"%p\" [label=\"[%ld]=%ld\"] [color=red] \n",
                     static_cast<const void *>(ptr + i), i, static_cast<long>(ptr[i]));
    } else {
        std::fprintf(dotFile, "\"%p\" [label=\"[%ld]=%ld\"] \n",
                     static_cast<const void *>(ptr + i), i, static_cast<long>(ptr[i]));
    }
}

void Heap2Dot(const ArrayElementTy *ptr,
              long n, 
              long root,
              const std::string &filePath,
              const std::string &graphName) {

    FILE *dotFile = std::fopen(filePath.c_str(), "w");
    if (dotFile) {
        std::fprintf(dotFile, "digraph %s {\n", graphName.c_str());

        //for (long i = 0; i <= n / 2 - 1; i++) {
        for (long i = 0; i < n; i++) {    
            long leftIndex = 2 * i + 1;
            long rightIndex = 2 * i + 2;

            PrintOneNode(dotFile, ptr, i, root);
            
            if (leftIndex < n) {
                std::fprintf(dotFile, "\"%p\" -> {\"%p\"} [label=\"L\"]\n",
                             static_cast<const void *>(ptr + i), static_cast<const void *>(ptr + leftIndex));
            }

            if (rightIndex < n) {
                std::fprintf(dotFile, "\"%p\" -> {\"%p\"} [label=\"R\"]\n",
                             static_cast<const void *>(ptr + i), static_cast<const void *>(ptr + rightIndex));
            }
        }
    
        std::fprintf(dotFile, "}\n");
        std::fclose(dotFile);
    }                
}


void HeapGenOneImage(const std::string &graphName, const std::string &fileName, long seqNo,
                     const ArrayElementTy *arr, long n, long root) {
    char seq[32] = {0};
    std::snprintf(seq, sizeof(seq), "_%04ld", seqNo);

    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    Heap2Dot(arr, n, root, dotFileName, graphName);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //std::printf("%s\n", command.c_str());

    // Execute the command in a child process (fork() + exec() on Linux)
    std::system(command.c_str());
}
