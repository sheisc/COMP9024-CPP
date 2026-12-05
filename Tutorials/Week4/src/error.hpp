#ifndef ERROR_HPP
#define ERROR_HPP

// Print an error message (printf-style) to stderr and exit
[[noreturn]] void Error(const char *format, ...);

#endif
