#ifndef ERROR_HPP
#define ERROR_HPP

// the declaration of a global variable
extern int ErrorCount;

// printf-style diagnostic; reports and exits.
[[noreturn]] void Error(const char *sccFile, int sccLine, const char *format, ...)
    __attribute__((format(printf, 3, 4)));
#endif
