// MEMORY_LAYOUT_HPP is a macro guard, further discussed in COMP9024/C/HowToMake/src/myadd.h (myadd.hpp in the C++ port)
#ifndef MEMORY_LAYOUT_HPP
#define MEMORY_LAYOUT_HPP


// The declaration of a global variable, not its definition
extern long year;
//  
extern const char *cptr;

// declaration of a global function
int test1();
// 
void TestMemoryLayout();

#endif