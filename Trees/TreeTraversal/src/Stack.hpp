#ifndef STACK_HPP
#define STACK_HPP

#include <cassert>

/*
    A generic stack based on a singly linked list.

    In C, the item type was fixed via "typedef ... STACK_ITEM_T;".
    In C++, we use a class template instead: Stack<T>.
 */
template <typename T>
class Stack {
public:
    using STACK_ITEM_T = T;

    // Create an empty stack
    Stack() = default;
    // Release the heap space (RAII)
    ~Stack();
    Stack(const Stack &) = delete;
    Stack &operator=(const Stack &) = delete;

    void Push(STACK_ITEM_T item);
    STACK_ITEM_T Pop();
    STACK_ITEM_T Peek() const;
    // Test whether the stack is empty
    bool IsEmpty() const { return n == 0; }

private:
    // the definition of a node in a linked list
    struct StackNode {
        StackNode *next;
        STACK_ITEM_T item;
    };
    // the top element on stack;
    // i.e., the first element in the linked list
    StackNode *top = nullptr;
    // number of elements on stack
    long n = 0;
};

/*
    Release the heap space

                ----------            ----------         ----------         ----------
  this  ----->  top         ------>     next      ------>  next      .....   next: nullptr
                n                       item               item              item
                ----------            ----------         ----------         ----------
                 Stack                StackNode          StackNode           StackNode
                                        ^                 ^
                                        cur               tmp
 */
template <typename T>
Stack<T>::~Stack() {
    StackNode *cur = top;
    while (cur != nullptr) {
        StackNode *tmp = cur->next;
        delete cur;
        cur = tmp;
    }
}

/*
    Push an item onto/at the top of the stack.
 */
template <typename T>
void Stack<T>::Push(STACK_ITEM_T item) {
    // Let the new node be the first node in the linked list
    StackNode *pNode = new StackNode{top, item};
    top = pNode;
    // increase the number of elements by 1
    n++;
}

/*
   Pop the top item from the stack.
 */
template <typename T>
typename Stack<T>::STACK_ITEM_T Stack<T>::Pop() {
    assert(!IsEmpty());
    // let 'pTop' point to the first node in the linked list
    StackNode *pTop = top;
    // remove the first node from the linked list
    top = pTop->next;
    // decrease the number of elements by 1
    n--;
    // save the data in a local variable on call stack before deleting the node
    STACK_ITEM_T item = pTop->item;
    delete pTop;
    return item;
}

// Peek the top item without popping
template <typename T>
typename Stack<T>::STACK_ITEM_T Stack<T>::Peek() const {
    assert(!IsEmpty());
    return top->item;
}

#endif
