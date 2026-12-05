#include "error.hpp"
#include <cstdarg>
#include <cstdio>
#include <cstdlib>

void Error(const char *format, ...) {
    va_list ap;

    va_start(ap, format);
    std::vfprintf(stderr, format, ap);
    va_end(ap);

    std::fprintf(stderr, "\n");

    std::exit(-1);
}
