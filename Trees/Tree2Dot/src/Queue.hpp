#ifndef QUEUE_HPP
#define QUEUE_HPP

/*
    A queue (based on a linked list) as a class template.

    In C, the item type is chosen by "typedef BiTreeNodePtr QUEUE_ITEM_T;".
    In C++, the item type is a template parameter T.
    The member functions are defined in Queue.cpp and explicitly instantiated there
    for the item types used in this project.
 */
template <typename T>
class Queue {
public:
    // Create an empty queue
    Queue() = default;
    // Release the heap space occupied by the queue (RAII)
    ~Queue();
    // A queue owns its nodes, so copying is disabled
    Queue(const Queue &) = delete;
    Queue &operator=(const Queue &) = delete;

    void Enqueue(T item);

    T Dequeue();

    bool IsEmpty() const;

    T Peek() const;

    // for debugging
    void Print() const;

private:
    // the definition of a node in a linked list
    struct QueueNode {
        QueueNode *next;
        T item;
    };
    // (1) point to the first node in the queue (2) nullptr when the queue is empty
    QueueNode *head = nullptr;
    // (1) point to the last node in the queue  (2) nullptr when the queue is empty
    QueueNode *tail = nullptr;
    // number of elements in the queue
    long n = 0;
};

#endif
