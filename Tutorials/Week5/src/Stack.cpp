#include <cstdio>
#include <cstdlib>
#include <cassert>
#include "Stack.hpp"

// Test whether the stack is empty
bool Stack::IsEmpty() const {
    return n == 0;
}

/*
    Release the heap space

                ----------            ----------         ----------         ----------
  this  ----->  top         ------>     next      ------>  next      .....   next: nullptr
                n                       item               item              item
                ----------            ----------         ----------         ----------
                 Stack                StackNode          StackNode           StackNode
                                        ^                 ^
                                        ^                 ^
                                        ^                 ^
                                        cur               tmp
 */
Stack::~Stack() {
    StackNode *cur = top;
    while (cur != nullptr) {
        StackNode *tmp = cur->next;
        delete cur;
        cur = tmp;
    }
}

/*
    Push an item onto/at the top of the stack.

                ----------            ----------         ----------         ----------
  this  ----->  top         ------>     next      ------>  next      .....   next: nullptr
                n                       item               item              item
                ----------            ----------         ----------         ----------
                 Stack                StackNode          StackNode           StackNode


                         ----------
          pNode ---->     next
                          item
                         ----------
                        StackNode

 */
void Stack::Push(STACK_ITEM_T item) {
    // save the item in the StackNode, and
    // let the node pointed to by pNode be the first node in the linked list
    StackNode *pNode = new StackNode{top, item};
    top = pNode;
    // increase the number of elements by 1
    n++;
}

/*
   Pop the top item from the stack.

   (1)  Before popping
                ----------            ----------         ----------         ----------
  this  ----->  top         ------>     next      ------>  next      .....   next: nullptr
                n                       item               item              item
                ----------            ----------         ----------         ----------
                 Stack                StackNode          StackNode           StackNode
                                       ^
                                       ^
                                       ^
                                StackNode *pTop

   (2)  After popping
                ----------                               ----------          ----------
  this  ----->    top        ----------------------->     next        .....   next: nullptr
                   n                                      item                item
                ----------                               ----------          ----------
                 Stack                                   StackNode            StackNode
                                    ----------
                                     next
                                     item
                                    ----------
                                    StackNode
                                       ^
                                       ^
                                       ^
                                StackNode *pTop
 */
STACK_ITEM_T Stack::Pop() {
    assert(!IsEmpty());
    // let 'pTop' point to the first node in the linked list
    StackNode *pTop = top;
    // remove the first node from the linked list
    top = pTop->next;
    // decrease the number of elements by 1
    n--;
    // save the data in a local variable on call stack before deleting the node
    STACK_ITEM_T item = pTop->item;
    // free the heap space
    delete pTop;
    return item;
}

// Peek the top item without popping
STACK_ITEM_T Stack::Peek() const {
    assert(!IsEmpty());

    STACK_ITEM_T item = top->item;
    return item;
}

void Stack::PrintStack() const {
    StackNode *cur = top;
    std::printf("Stack: ");
    while (cur != nullptr) {
        std::printf("%ld", cur->item);
        cur = cur->next;
        if (cur) {
            std::printf(" --> ");
        }
    }
    std::printf("\n");
}
