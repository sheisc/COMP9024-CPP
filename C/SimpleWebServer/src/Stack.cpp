#include <cassert>
#include "Stack.hpp"

// The definitions of StackNode and Stack (based on a linked list) are in Stack.hpp

// Test whether the stack is empty
bool Stack::IsEmpty() const {
    return n == 0;
}

// Create a stack: see the constructor Stack() in Stack.hpp (an empty stack, top == nullptr, n == 0)

/*
    Release the heap space
 
                ----------            ----------         ----------         ----------      
  pStack -----> top         ------>     next      ------>  next      .....   next: NULL                           
                n                       item               item              item          
                ----------            ----------         ----------         ----------  
               struct Stack           StackNode          StackNode           StackNode   
                                        ^                 ^
                                        ^                 ^
                                        ^                 ^
                                        cur               tmp                        
 */
Stack::~Stack() {
    StackNode *cur = top;
    while(cur != nullptr) {
        StackNode *tmp = cur->next;
        delete cur;
        cur = tmp;
    }
}

/*
    Push an item onto/at the top of the stack.
 
                ----------            ----------         ----------         ----------      
  pStack -----> top         ------>     next      ------>  next      .....   next: NULL                           
                n                       item               item              item          
                ----------            ----------         ----------         ----------  
               struct Stack           StackNode          StackNode           StackNode   
                      

                         ----------
          pNode ---->     next    
                          item     
                         ----------
                        StackNode

 */
void Stack::Push(STACK_ITEM_T item) {
    StackNode *pNode = new StackNode;
    // save the item in the StackNode
    pNode->item = item;
    // Let the node pointed to by pNode be the first node in the linked list        
    pNode->next = top;    
    top = pNode;
    // increase the number of elements by 1
    n++;
}

/*
   Pop the top item from the stack.
               
   (1)  Before popping
                ----------            ----------         ----------         ----------      
  pStack -----> top         ------>     next      ------>  next      .....   next: NULL                           
                n                       item               item              item          
                ----------            ----------         ----------         ----------  
               struct Stack           StackNode          StackNode           StackNode  
                                       ^
                                       ^
                                       ^
                                StackNode *top  

   (2)  After popping
                ----------                               ----------          ----------      
  pStack ----->   top        ----------------------->     next        .....   next: NULL              
                   n                                      item                item    
                ----------                               ----------          ----------  
               struct Stack                              StackNode            StackNode   
                                    ----------
                                     next     
                                     item     
                                    ----------
                                    StackNode 
                                       ^
                                       ^
                                       ^
                                StackNode *top        
 */
STACK_ITEM_T Stack::Pop() {
    assert(!IsEmpty());
    // let 'pTop' point to the first node in the linked list
    StackNode *pTop = top;
    // remove the first node from the linked list
    top = pTop->next;
    // decrease the number of elements by 1
    n--;
    // save the data in a local variable on call stack before calling delete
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

