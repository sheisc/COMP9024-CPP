#include <cstdio>
#include <string>
#include "LfuCache.hpp"

int main() {
    long n = 4;
    std::string info;
    // put()
    LfuCache cache(n);
    for (long i = 1; i <= n; i++) {
        cache.Put(i, i * 10);
        info = "put(" + std::to_string(i) + ", " + std::to_string(i * 10) + ")";
        cache.Print(info.c_str());
    }
    // get(), repeat twice
    long value = 0;
    for (long repeat = 1; repeat < 2; repeat++) {
        for (long i = 1; i <= n; i++) {
            bool found = cache.Get(i, value);
            info = "get(" + std::to_string(i) + ")";
            cache.Print(info.c_str());
            if (found) {
                std::printf("<%ld, %ld>\n", i, value);
            }
        }
    }
    // put new keys
    for (long i = n + 1; i <= 2 * n; i++) {
        cache.Put(i, i * 10);
        info = "put(" + std::to_string(i) + ", " + std::to_string(i * 10) + ")";
        cache.Print(info.c_str());
    }
    // the cache is released automatically by its destructor (RAII)
    return 0;
}
