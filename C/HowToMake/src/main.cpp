#include <cstdio>   // Standard library header files, std::printf(), std::scanf()
#include "myadd.hpp"  // User-defined header files
#include "mysub.hpp"
#include "main.hpp"

//int main(int argc, char **argv, char **env) {
//int main(int argc, char **argv) {
//int main(int argc) {
int main() {    
    int a = 9000;
    int b = 24;
    std::printf("Hello COMP9024\n");
    std::printf("add(%d, %d) = %d\n", a, b, add(a, b));
    std::printf("sub(%d, %d) = %d\n", a, b, sub(a, b));   
    return 0;
}

