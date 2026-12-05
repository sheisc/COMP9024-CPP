#include "Queue.hpp"
#include "RedBlackTree.hpp"
#include "BTree.hpp"

// Queue<T> is a class template implemented in Queue.hpp.
// In C, QUEUE_ITEM_T was 'void *' so that one queue could hold both kinds of nodes.
// In C++, we explicitly instantiate the two type-safe versions used in this project.
template class Queue<RBTreeNodePtr>;
template class Queue<BTreeNode *>;
