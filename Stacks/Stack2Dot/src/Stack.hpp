#ifndef STACK_HPP
#define STACK_HPP

#include <string>

using STACK_ITEM_T = long;

// An array-based stack.
// C version: struct Stack + CreateStack()/ReleaseStack()/StackPush()/StackPop()/StackPeek()/StackIsEmpty().
// In C++, the constructor/destructor (RAII) replace CreateStack()/ReleaseStack().
class Stack {
public:
    Stack();                        // CreateStack()
    ~Stack();                       // ReleaseStack()

    // A stack owns heap memory, so copying is disabled (avoid double delete[])
    Stack(const Stack &) = delete;
    Stack &operator=(const Stack &) = delete;

    void Push(STACK_ITEM_T item);   // StackPush()
    STACK_ITEM_T Pop();             // StackPop()
    STACK_ITEM_T Peek() const;      // StackPeek()
    bool IsEmpty() const;           // StackIsEmpty()

    // StackGenOneImage()
    void GenOneImage(const std::string &graphName, const std::string &fileName, long seqNo) const;

private:
    bool IsFull() const;            // StackIsFull()
    void ToDot(const std::string &filePath, const std::string &graphName, int displayVisited) const; // Stack2Dot()

    // the current capacity size of a stack, in the number of items, not in bytes
    long size;
    // the stack top position
    long top;
    // pItems points to an array dynamically allocated in heap
    STACK_ITEM_T *pItems;
};

#endif
