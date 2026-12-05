#ifndef EMIT_HPP
#define EMIT_HPP
#include "func.hpp"
/*******************************************************
    .data
    .input_fmtstr:	.string	"%ld"
    .output_fmtstr:	.string	"%ld\012"
 *******************************************************/
#define INPUT_FORMAT_STR_NAME ".input_fmtstr"
#define OUTPUT_FORMAT_STR_NAME ".output_fmtstr"

// A printf-style variadic function (see emit.cpp)
void DoEmitAssembly(int indents, const char *fmt, ...);

/******************************************************************
                     Variadic Templates

    In C, EmitAssembly() etc. were variadic macros.
    In C++, we use variadic function templates instead:
    they are type-checked functions, but still forward any number of
    arguments to the printf-style DoEmitAssembly().

    Example:
        Given a call

        EmitAssembly("subq $%d, %%rsp", STACK_SIZE_ALIGNED(frameSize))

        We have

        DoEmitAssembly(1, "subq $%d, %%rsp", STACK_SIZE_ALIGNED(frameSize));

    Note: arguments must be printf-compatible (int, long, const char *, ...),
    so std::string arguments are passed via .c_str().

    See https://en.cppreference.com/w/cpp/language/parameter_pack
 ******************************************************************/
template <typename... Args> void EmitAssembly(const char *fmt, Args... args) {
    DoEmitAssembly(1, fmt, args...);
}

template <typename... Args> void EmitComments(const char *fmt, Args... args) {
    DoEmitAssembly(9, fmt, args...);
}

template <typename... Args> void EmitLabel(const char *fmt, Args... args) {
    DoEmitAssembly(0, fmt, args...);
}

template <typename... Args>
void EmitIntroduction(const char *fmt, Args... args) {
    DoEmitAssembly(0, fmt, args...);
}

template <typename... Args> void EmitIR(const char *fmt, Args... args) {
    DoEmitAssembly(5, fmt, args...);
}

void EmitPrologue(AstFuncDefNodePtr func);
void EmitEpilogue();

#endif
