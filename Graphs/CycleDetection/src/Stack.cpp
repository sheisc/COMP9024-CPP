#include <cstdio>
#include "Stack.hpp"

void TestIterator() {
    // Create a stack
    Stack<STACK_ITEM_T> stack;
    // Push 20, 24, 90 in turn
    stack.Push(20);
    stack.Push(24);
    stack.Push(90);
    // Get an iterator of the stack
    auto it = stack.GetIterator();
    // visit each element of the stack: 90, 24, 20
    while (it.HasNext()) {
        STACK_ITEM_T item = it.NextItem();
        std::printf("NextItem(it) = %ld\n", static_cast<long>(item));
    }
    // All the elements are still on the stack
    stack.PrintStack();
    // The heap space is released by the destructor of stack
}
