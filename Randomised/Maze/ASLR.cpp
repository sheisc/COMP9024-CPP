#include <cstdio>

int main() {
    int year = 2024;
    printf("&year == %p \n", static_cast<void *>(&year));
    return 0;
}
