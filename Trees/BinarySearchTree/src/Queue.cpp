#include <cassert>
#include <cstdio>
#include "Queue.hpp"
#include "BiTree.hpp"


template <typename T>
void Queue<T>::Print() const {
    QueueNode *cur = head;
    printf("Queue: ");
    while (cur != nullptr) {
        printf("%p", static_cast<const void *>(cur->item));
        cur = cur->next;
        if (cur) {
            printf(" --> ");
        }
    }
    printf("\n");
}


/*
    Release the heap space occupied by the queue.

                ----------            ----------         ----------         ----------      
     this ----> head         ------>     next      ------>  next      .....   next: nullptr                           
                tail                     item               item              item          
                n                     ----------         ----------         ----------  
                -----------
               Queue                  QueueNode           QueueNode           QueueNode   
                                       ^                  ^  
                                       ^                  ^   
                                       ^                  ^  
                                       cur                tmp                

 */                                                                              
template <typename T>
Queue<T>::~Queue() {
    QueueNode *cur = head;
    // free the heap space of all nodes in the queue
    while (cur != nullptr) {
        QueueNode *tmp = cur->next;
        delete cur;
        cur = tmp;
    }
}

/*
    Add one node at the tail of the queue.

                ----------            ----------         ----------         ----------      
     this ----> head         ------>     next      ------>  next      .....   next: nullptr                           
                tail                     item               item              item          
                n                     ----------         ----------         ----------  
                -----------
               Queue                  QueueNode           QueueNode           QueueNode   
                                                                              ^
                                                                              ^
                                                                              ^
                                                                              tail


                                                                ----------
                                                pNode ---->     next  nullptr
                                                                item     
                                                                ----------
                                                                QueueNode

 */
template <typename T>
void Queue<T>::Enqueue(T item) {
    // The node pointed to by pNode is inserted as the last node in the queue
    QueueNode *pNode = new QueueNode{nullptr, item};
    // Test whether the queue is empty
    if (IsEmpty()) {        
        head = pNode;
        tail = pNode; 
    } else {
        tail->next = pNode;
        tail = pNode;
    }
    // increase the number of nodes by 1
    n++;
}

/*
    Remove the first node from the queue.

                ----------            ----------         ----------         ----------      
     this ----> head         ------>     next      ------>  next      .....   next: nullptr                           
                tail                     item               item              item          
                n                     ----------         ----------         ----------  
                -----------
               Queue                  QueueNode           QueueNode           QueueNode   
                                       ^                                        ^
                                       ^                                        ^
                                       ^                                        ^
                                       ^                                       tail
                                       pNode 

 */
template <typename T>
T Queue<T>::Dequeue() {
    assert(!IsEmpty());
    // let pNode point to the first node
    QueueNode *pNode = head;
    // remove the first node from the queue
    head = pNode->next;
    // If the queue becomes empty after Dequeue(),
    // we also need to set tail to be nullptr
    if (head == nullptr) {
        tail = nullptr;
    }
    // decrease the number of nodes by 1
    n--;
    // save the data in a local variable on call stack before deleting pNode
    T item = pNode->item;
    delete pNode;
    return item;
}

template <typename T>
bool Queue<T>::IsEmpty() const {
    return n == 0;
}

template <typename T>
T Queue<T>::Peek() const {
    assert(!IsEmpty());
    return head->item;
}

// Explicit instantiation for the item type used in this project
template class Queue<const BiTreeNode *>;
