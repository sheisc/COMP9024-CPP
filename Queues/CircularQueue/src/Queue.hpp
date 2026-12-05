#ifndef QUEUE_HPP
#define QUEUE_HPP

#include <string>
#include <vector>

using QUEUE_ITEM_T = long;

// number of items, not in bytes, INITIAL_QUEUE_SIZE  >= 2
constexpr long INITIAL_QUEUE_SIZE = 2;

// The type definition of Circular Queue (based on an array)
class Queue {
public:
    // Create an empty queue (CreateQueue() in C).
    // The heap space is released by the destructor of std::vector (RAII), so there is no ReleaseQueue().
    Queue();

    void Enqueue(QUEUE_ITEM_T item);

    QUEUE_ITEM_T Dequeue();

    bool IsEmpty() const;

    QUEUE_ITEM_T Peek() const;

    // for debugging
    void Print() const;

    long Length() const;

    void GenOneImage(const std::string &graphName, const std::string &fileName, long seqNo) const;

private:
    // The index of the first element in the queue
    long head;
    // The index of the next available slot
    long tail;
    // The current capacity of the queue.
    // At most (size - 1) elements are used for simplifying Enqueue(), IsFull(), IsEmpty(), ...
    long size;
    // An array dynamically allocated on heap
    std::vector<QUEUE_ITEM_T> items;

    long NextPosition(long cur) const;
    bool IsFull() const;
    void Resize();
    bool IsLegalIndex(long i) const;
    void ToDot(const std::string &filePath, const std::string &graphName, bool displayVisited) const;
};

#endif
