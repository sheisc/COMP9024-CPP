#include <cstdio>
#include <cassert>
#include "Queue.hpp"


void Queue::Print() const {
    QueueNode *cur = head;
    printf("Queue: ");
    while (cur != nullptr) {
        printf("%ld", static_cast<long>(cur->item));
        cur = cur->next;
        if(cur) {
            printf(" --> ");
        }
    }
    printf("\n");
}


/*
    Create an empty queue (the constructor plays the role of CreateQueue() in C).

                ----------       
  this   -----> head: nullptr                                    
                tail: nullptr             
                n   :  0         
                -----------
               class Queue     

 */ 
Queue::Queue(): head{nullptr}, tail{nullptr}, n{0} {
}

/*
    Release the heap space occupied by the queue (the destructor plays the role of ReleaseQueue() in C).

                ----------            ----------         ----------         ----------      
  this   -----> head         ------>     next      ------>  next      .....   next: nullptr                           
                tail                     item               item              item          
                n                     ----------         ----------         ----------  
                -----------
               class Queue            QueueNode           QueueNode           QueueNode   
                                       ^                  ^  
                                       ^                  ^   
                                       ^                  ^  
                                       cur                tmp                

 */                                                                              
Queue::~Queue() {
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
  this   -----> head         ------>     next      ------>  next      .....   next: nullptr                           
                tail                     item               item              item          
                n                     ----------         ----------         ----------  
                -----------
               class Queue            QueueNode           QueueNode           QueueNode   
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
void Queue::Enqueue(QUEUE_ITEM_T item) {
    // new throws std::bad_alloc on failure (instead of returning NULL like malloc())
    QueueNode *pNode = new QueueNode;
    // The node pointed to by pNode is inserted as the last node in the queue
    pNode->item = item;
    pNode->next = nullptr;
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
  this   -----> head         ------>     next      ------>  next      .....   next: nullptr                           
                tail                     item               item              item          
                n                     ----------         ----------         ----------  
                -----------
               class Queue            QueueNode           QueueNode           QueueNode   
                                       ^                                        ^
                                       ^                                        ^
                                       ^                                        ^
                                       ^                                       tail
                                       pNode 

 */
QUEUE_ITEM_T Queue::Dequeue() {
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
    // save the data in a local variable on call stack before calling delete
    QUEUE_ITEM_T item = pNode->item;
    delete pNode;
    return item;
}

bool Queue::IsEmpty() const {
    return n == 0;
}

QUEUE_ITEM_T Queue::Peek() const {
    assert(!IsEmpty());
    QUEUE_ITEM_T item = head->item;
    return item;
}
