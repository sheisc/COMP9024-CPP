#ifndef QUEUE_HPP
#define QUEUE_HPP


using QUEUE_ITEM_T = long;

// A linked-list-based queue.
// C version: struct Queue + CreateQueue()/ReleaseQueue()/QueueEnqueue()/QueueDequeue()/QueueIsEmpty()/QueuePeek().
// In C++, the constructor/destructor (RAII) replace CreateQueue()/ReleaseQueue().
class Queue {
public:
    Queue();                            // CreateQueue()
    ~Queue();                           // ReleaseQueue()

    // A queue owns its heap-allocated nodes, so copying is disabled (avoid double delete)
    Queue(const Queue &) = delete;
    Queue &operator=(const Queue &) = delete;

    void Enqueue(QUEUE_ITEM_T item);    // QueueEnqueue()
    QUEUE_ITEM_T Dequeue();             // QueueDequeue()
    bool IsEmpty() const;               // QueueIsEmpty()
    QUEUE_ITEM_T Peek() const;          // QueuePeek()

    // for debugging
    void Print() const;                 // PrintQueue()

private:
    // the definition of a node in a linked list
    struct QueueNode {
        QueueNode *next;
        QUEUE_ITEM_T item;
    };

    // (1) point to the first node in the queue (2) nullptr when the queue is empty
    QueueNode *head;
    // (1) point to the last node in the queue  (2) nullptr when the queue is empty
    QueueNode *tail;    
    // number of elements in the queue
    long n;
};

#endif
