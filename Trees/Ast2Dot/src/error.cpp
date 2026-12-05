#include "error.hpp"
#include <cstdarg>
#include <cstdio>
#include <cstdlib>

void Error(const char *format, ...) {
    va_list ap;

    va_start(ap, format);
    vfprintf(stderr, format, ap);
    va_end(ap);

    fprintf(stderr, "\n");

    exit(-1);
}
