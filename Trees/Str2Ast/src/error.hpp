#ifndef ERROR_HPP
#define ERROR_HPP

// A printf-like function: report an error on stderr and exit
[[noreturn]] void Error(const char *format, ...);

#endif
