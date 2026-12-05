#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cassert>
#include <algorithm>
#include "Queue.hpp"

// Get the next position in the circular queue
long Queue::NextPosition(long cur) const {
    long nextPos = (cur + 1) % size;
    return nextPos;
}

// Only (size - 1) slots are used
bool Queue::IsFull() const {
    return head == NextPosition(tail);
    // return head == (tail + 1) % size;
}

bool Queue::IsEmpty() const {
    return head == tail;
}




void Queue::Print() const {
   
    long cur = head;
    printf("Queue(head = %ld, tail = %ld, size = %ld, len = %ld): ", 
            head, tail, size, Length());
    while (cur != tail) {
        printf("%ld ", static_cast<long>(items[cur]));
        cur = NextPosition(cur);
    }
    printf("\n");
}

/*
    Create an empty queue.

                  ----------                   ----------------             
    this  ----->  head                          items[size-1]                                 
                  tail                                                                            
                  size                            ...                            
                  items       --------------->  items[1]                         
                                                items[0]                                     
                  -----------                  ----------------
                   Queue                        Array on the heap

 */ 
Queue::Queue(): head(0), tail(0), size(INITIAL_QUEUE_SIZE), items(INITIAL_QUEUE_SIZE) {
    static_assert(INITIAL_QUEUE_SIZE >= 2, "INITIAL_QUEUE_SIZE >= 2");
}


// This function is used to increase the capacity of the queue when it is full.
void Queue::Resize() {
    assert(IsFull());
    //printf("\t\t\t\t\t\t\t\t ................ ResizeQueue() ...............\n");

    long newSize = size * 2;
    std::vector<QUEUE_ITEM_T> newItems(newSize);

    if (tail > head) {
        /*
        Items in the queue:
                                                                     (Not Used)
            items[0] items[1] items[2]  ...   items[size - 2]  items[size - 1]
             ^                                                          ^
             ^                                                          ^
             |                                                          |
             head==0                                                     tail==size -1

         */
        std::copy(items.begin() + head, items.begin() + tail, newItems.begin() + head);
    } else {
        assert(tail < head);
        /*
        Items in the queue:
                          (Not Used)                                          
            items[0] ...  items[i] ...  items[k]  ...   items[size - 2]  items[size - 1]
                             ^               ^                                                         
                             ^               ^                                                         
                             |               |                                                         
                            tail==i          head==k

                                             | .............  n2  ....................|                                    
            |... n1  ...|

            There are n2 elements from items[head] to items[size-1].

            There are n1 elements from items[0] to items[tail - 1].

         */        
        long n2 = (size - head);
        long n1 = tail - 0;
        std::copy(items.begin() + head, items.end(), newItems.begin() + head);
        // n1 might be 0 when tail is 0
        if (n1 > 0) {
            std::copy(items.begin(), items.begin() + tail, newItems.begin() + head + n2);
        }
        // adjust the position of tail
        tail = head + n1 + n2;
    }
    // the old array is released when newItems (now holding the old array) goes out of scope
    items.swap(newItems);
    size = newSize;
}


void Queue::Enqueue(QUEUE_ITEM_T item) {
    if (IsFull()) {
        Resize();
    }

    items[tail] = item;
    // let tail point to the next available slot
    tail = NextPosition(tail);
}


QUEUE_ITEM_T Queue::Dequeue() {
    assert(!IsEmpty());

    // Get the first element
    QUEUE_ITEM_T item = items[head];
    // Its successor now becomes the new first element
    head = NextPosition(head);

    return item;
}


QUEUE_ITEM_T Queue::Peek() const {
    assert(!IsEmpty());
    QUEUE_ITEM_T item = items[head];
    return item;
}

// Get the number of elements in the queue
long Queue::Length() const {
    long n;

    if (tail >= head) {
        n = tail - head;
    } else {
        n = tail + size - head;
    }
    return n;
}

////////////////////////////// Queue2Dot (for visualizing the algorithm) ///////////////////////////////////////

bool Queue::IsLegalIndex(long i) const {
    if (!IsEmpty()) {
        if (tail > head) {
            return (i >= head) && (i < tail);
        } else { // tail < head
            return (i >= head && i <= size - 1) || (i >= 0 && i < tail);
        }
    } else {
        return false;
    }
}

// A fake address used as the name of a pseudo node in the dot file
static const void *PseudoNode(std::intptr_t addr) {
    return reinterpret_cast<const void *>(addr);
}

/*
    Dot Files
 */
void Queue::ToDot(const std::string &filePath,
                  const std::string &graphName,
                  bool displayVisited) const {
    (void) displayVisited;

    FILE *dotFile = fopen(filePath.c_str(), "w");
    /*
        FIXME:  check sanity of the parameters.
     */
    if (dotFile) {
        //char *edgeConnectorStr = "->";
        fprintf(dotFile, "digraph %s {\n", graphName.c_str());
        fprintf(dotFile, "rankdir=\"LR\";\n");
        
        const QUEUE_ITEM_T *pItems = items.data();
        long cur = 0;
        const void *pseudoQueueNode = PseudoNode(-8);
        fprintf(dotFile, "\"%p\" [label=\"size=%ld, n=%ld\"]  \n", 
                pseudoQueueNode, size, Length());

        fprintf(dotFile, "\"%p\" -> \"%p\" [style=invis] \n", pseudoQueueNode, static_cast<const void *>(pItems + cur));

        while (cur < size) {
            // test whether there is a successor
            if (cur + 1 < size) {
                fprintf(dotFile, "\"%p\" -> \"%p\" \n", static_cast<const void *>(pItems + cur), static_cast<const void *>(pItems + cur + 1));
            }
            // draw the current node
            if (IsLegalIndex(cur)) {
                fprintf(dotFile, "\"%p\" [label=\"%ld\"] [shape=box] \n", static_cast<const void *>(pItems + cur), pItems[cur]);
            } else {
                fprintf(dotFile, "\"%p\" [label=\" \"] [color=grey] [shape=box] [style=filled] \n", static_cast<const void *>(pItems + cur));
            }            
            // draw the head index
            if (cur == head) {
                const void *pseudoHeadNode = PseudoNode(-16);
                fprintf(dotFile, "\"%p\" -> {\"%p\"}  [color=orange]\n", pseudoHeadNode, static_cast<const void *>(pItems + cur));
                fprintf(dotFile, "\"%p\" [label=\"head=%ld\"] [shape=hexagon]\n", pseudoHeadNode, cur);                
            }
            // draw the tail index
            if (cur == tail) {
                const void *pseudoTailNode = PseudoNode(-24);
                fprintf(dotFile, "\"%p\" -> {\"%p\"}  [color=blue]\n", pseudoTailNode, static_cast<const void *>(pItems + cur));
                fprintf(dotFile, "\"%p\" [label=\"tail=%ld\"] [shape=hexagon]\n", pseudoTailNode, cur); 
            }
            cur++;
        }      
        fprintf(dotFile, "}\n");
        fclose(dotFile);
    }                
}


void Queue::GenOneImage(const std::string &graphName, const std::string &fileName, long seqNo) const {
    char seqStr[16] = {0};
    snprintf(seqStr, sizeof(seqStr), "_%04ld", seqNo);

    std::string dotFileName = fileName + seqStr + ".dot";
    std::string pngFileName = fileName + seqStr + ".png";

    ToDot(dotFileName, graphName, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //printf("%s\n", command.c_str());
    
    // Execute the command in a child process (fork() + exec() on Linux)
    system(command.c_str()); 
}
