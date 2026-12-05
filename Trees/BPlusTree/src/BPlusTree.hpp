#ifndef BPlusTree_HPP
#define BPlusTree_HPP

#include <memory>
#include <vector>

/*
    For non-root BPlusTree nodes, the range of the number of keys

        [MIN_NUM_OF_KEYS, MAX_NUM_OF_KEYS]
 */
constexpr long MIN_NUM_OF_KEYS(long md)         { return md - 1; }

constexpr long MAX_NUM_OF_KEYS(long md)         { return 2 * md - 1; }

// md-way tree, except the root
constexpr long MIN_NUM_OF_CHILDREN(long md)     { return md; }

constexpr long MAX_NUM_OF_CHILDREN(long md)     { return 2 * md; }


constexpr long UNUSED_SLOT_KEY_VALUE = -1;

// (In C, these switches are macros used with #ifdef.)
constexpr bool ENABLE_OUT_OF_ORDER_TEST = false;

constexpr bool ENABLE_TEST_OUTPUT = true;

constexpr bool USE_KEY_VALUE_GAP_FOR_TESTING = true;

constexpr long KEY_VALUE_GAP_FOR_TESTING = 9;

// for BPlusTree-related API, visible to users
using BPlusTreeKeyTy = long;
using BPlusTreeValueTy = long;


struct BPlusTreeNode;

/*
    In C:

        union {
            struct BPlusTreeNode **pChildren;
            BPlusTreeKeyTy *values;
        }

    The C version stores a data pointer (value) of a leaf node in the same slot as a child pointer
    by casting it to (struct BPlusTreeNode *).
    In C++, a slot has two fields instead of a cast:

        (1) For internal nodes, 
            'child' is used.  It acts as 'pChildren[i]' in BPlusTree.

        (2) For leaf nodes,
            'value' is used.  It is a DataPointer.

    Slots are always moved as a whole, just like the C version moves pChildren[i].
 */
struct ChildSlot {
    BPlusTreeNode *child = nullptr;
    BPlusTreeValueTy value = 0;
};

struct BPlusTreeNode {
    // MAX_NUM_OF_KEYS(md) + 1 keys (one more key for the extra slot in leaf nodes)
    std::vector<BPlusTreeKeyTy> keys;
    // MAX_NUM_OF_CHILDREN(md) slots, see ChildSlot above
    std::vector<ChildSlot> pChildren;

    /*
        md:  minimum degree.

             at least md-way tree
        
        For non-root nodes, md is the minimum number of children of a BPlusTree node.
     */
    long md = 0;
    /*
        The number of keys stored in this node.

        md - 1 <= nk <= 2 * md - 1
     */
    long nk = 0;    
    // whether this node is the leaf node
    bool isLeaf = false;
    // whether the node has been visited
    bool visited = false;
    //
    BPlusTreeNode *next = nullptr;

    BPlusTreeNode(long minDegree, bool leaf);
};

struct BPlusTree {
    /*
        The root node of a BPlusTree is treated differently from other nodes.
     */
    BPlusTreeNode *root = nullptr;
    /*
        For non-root nodes, minDegree is the minimum number of children of a BPlusTree node
     */
    long minDegree = 0;    

    explicit BPlusTree(long md) : minDegree(md) {}
    // Release all the nodes (RAII)
    ~BPlusTree();
    // A BPlusTree owns its nodes, so copying is disabled
    BPlusTree(const BPlusTree &) = delete;
    BPlusTree &operator=(const BPlusTree &) = delete;
};


std::unique_ptr<BPlusTree> CreateBPlusTree(long minDegree);

// In C++, the destructor of BPlusTree does the job (called when the unique_ptr is reset).
void ReleaseBPlusTree(std::unique_ptr<BPlusTree> &pBPlusTree);

void BPlusTreeInsert(BPlusTree *pBPlusTree, BPlusTreeKeyTy k, BPlusTreeValueTy v);

void BPlusTreeTraverse(BPlusTree *pBPlusTree);

BPlusTreeNode *BPlusTreeSearch(BPlusTree *pBPlusTree, BPlusTreeKeyTy k, BPlusTreeValueTy *pVal);

void BPlusTreeDelete(BPlusTree *pBPlusTree, BPlusTreeKeyTy k);

void BPlusTreeRangeQuery(BPlusTree *pBPlusTree, BPlusTreeKeyTy startKey, BPlusTreeKeyTy endKey);

#endif
