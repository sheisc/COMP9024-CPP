#include <cassert>
#include <cstdio>
#include "BPlusTree.hpp"
#include "BPlusTree2Dot.hpp"

static void BPlusTreeNodeDelete(BPlusTreeNode *pNode, BPlusTreeKeyTy k);
static void BPlusTreeNodeFill(BPlusTreeNode *pNode, long i);
static BPlusTreeNode * BPlusTreeNodeGetPredecessor(BPlusTreeNode *pNode, long i);
static BPlusTreeNode * BPlusTreeNodeGetSuccessor(BPlusTreeNode *pNode, long i);
static void BPlusTreeNodeMerge(BPlusTreeNode *pNode, long index);



static long imgCount = 0;

///////////////////////////// BPlusTreeNode ///////////////////////////////////////////////////////////////////////
static BPlusTreeValueTy GetValue(BPlusTreeNode *pNode, long i) {
    if (pNode->isLeaf) {
        return pNode->pChildren[i].value;
    } else {
        BPlusTreeNode *cur = pNode->pChildren[i].child;
        while (!cur->isLeaf) {
            cur = cur->pChildren[cur->nk].child;
        }
        return cur->pChildren[cur->nk].value;
    }   
}

/*    
    A leaf node contains an extra slot to store a key-value pair from one of its ancestor nodes.
    Update the extra slot with (pNode->keys[i], val).
 */
static void UpdateExtraSlotInLeaf(BPlusTreeNode *pNode, long i, BPlusTreeValueTy val) {
    if (!pNode->isLeaf) {
        BPlusTreeNode *cur = pNode->pChildren[i].child;
        while (!cur->isLeaf) {
            cur = cur->pChildren[cur->nk].child;
        }
        cur->keys[cur->nk] = pNode->keys[i];  
        cur->pChildren[cur->nk].value = val;   
    }
}

BPlusTreeNode::BPlusTreeNode(long minDegree, bool leaf)
    : md(minDegree), nk(0), isLeaf(leaf), visited(false), next(nullptr) {
    // FIXME: B+ Tree
    // one more key (all initialized to 0)
    keys.resize(MAX_NUM_OF_KEYS(minDegree) + 1, 0);
    // all slots are initialized to {nullptr, 0}
    pChildren.resize(MAX_NUM_OF_CHILDREN(minDegree));
}

static BPlusTreeNode *CreateBPlusTreeNode(long minDegree, bool isLeaf) {
    return new BPlusTreeNode(minDegree, isLeaf);
}

// The vectors keys and pChildren are released by their destructors.
static void FreeOneNode(BPlusTreeNode *pNode) {
    delete pNode;
}


static void ReleaseBPlusTreeNode(BPlusTreeNode *pNode) {
    if (pNode) {
        for (long i = 0; i <= pNode->nk; i++) {
            if (!pNode->isLeaf) {
                ReleaseBPlusTreeNode(pNode->pChildren[i].child);
            }         
        }
        FreeOneNode(pNode);
    }
}

#if 0
/*
    This function returns false if k is not found.
    It returns true if k exists.
 */
static bool BPlusTreeNodeFindKeyInCurNode(BPlusTreeNode *pNode, BPlusTreeKeyTy k, long &index) {
    long i = 0;
    while (i < pNode->nk && pNode->keys[i] < k) {
        i++;
    }
    index = i;
    if (i >= pNode->nk || pNode->keys[i] > k) { // not found
        return false;
    } else {
        return true;
    }
}
#else
/*
    Binary search.

    The array elements pNode->keys[0 .. pNode->nk - 1] are in ascending order.

    This function returns true when @k is found,
    index is the index of the found element.
    If there are more than one @k in pNode->keys[], it returns the leftmost one.

    Otherwise it returns false, with index being either pNode->nk or the index of 
    the first element in pNode->keys[] which is larger than @k.
 */
static bool BPlusTreeNodeFindKeyInCurNode(BPlusTreeNode *pNode, BPlusTreeKeyTy k, long &index) {
    //[left, right)
    long left = 0;
    long right = pNode->nk;
    while (left < right) {
        long mid = left + (right - left) / 2;
        if (pNode->keys[mid] < k) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    index = right;
    return right < pNode->nk && pNode->keys[right] == k;      
}
#endif

static void PrintKV(BPlusTreeKeyTy k, BPlusTreeValueTy v) {
    if constexpr (ENABLE_TEST_OUTPUT) {
        printf("%9ld  %9ld \n", (long) k, (long) v);
    }

    if constexpr (USE_KEY_VALUE_GAP_FOR_TESTING) {
        assert(((long) v) == ((long) k) + KEY_VALUE_GAP_FOR_TESTING); 
    }
}

static bool BPlusTreeNodeIsFull(BPlusTreeNode *pNode) {
    assert(pNode);
    return pNode->nk == 2 * pNode->md - 1;
}

static void BPlusTreeNodeTraverse(BPlusTreeNode *pNode) {
    if (pNode) {
        long i;
        for (i = 0; i < pNode->nk; i++) {
            if (!pNode->isLeaf) {
                BPlusTreeNodeTraverse(pNode->pChildren[i].child);
            }
            BPlusTreeKeyTy k = pNode->keys[i];
            BPlusTreeValueTy v = GetValue(pNode, i);
            PrintKV(k, v);
          
        }
        // right-most child
        if (!pNode->isLeaf) {
            BPlusTreeNodeTraverse(pNode->pChildren[i].child);
        }
    }
}


static BPlusTreeNode * BPlusTreeNodeSearch(BPlusTreeNode *pNode, BPlusTreeKeyTy k, BPlusTreeValueTy *pVal) {
    if (!pNode) {
        return nullptr;
    } else {
        long i = 0;
        if (BPlusTreeNodeFindKeyInCurNode(pNode, k, i)) {
            if (pVal) {
                *pVal = GetValue(pNode, i);
            }
            return pNode;
        } else {
            // not found:  recursively search the child
            if (!pNode->isLeaf) {
                return BPlusTreeNodeSearch(pNode->pChildren[i].child, k, pVal);
            } else {
                return nullptr;
            }
        }
    }
}

/////////////////////////////////////// Insert() //////////////////////////////////////////////////

/*
    Split the keys in a full child node pChild into three parts.
    (1) the first (md - 1) keys are kept in the child
    (2) the middle key is moved to its parent
    (3) create a right sibling for saving the last (md - 1) keys.
 */
static void BPlusTreeNodeSplitFullChild(BPlusTree *pBPlusTree, BPlusTreeNode *pParent, int i, BPlusTreeNode *pChild) {
    long md = pChild->md;
    assert(pChild->nk == (2 * md - 1));
    BPlusTreeNode *pSibling = CreateBPlusTreeNode(md, pChild->isLeaf);
    // set the number of keys in pSibling to be (md - 1)
    pSibling->nk = md - 1;

    // Copy md slots from pChild to pSibling.        
    for (long j = 0; j <= pSibling->nk; j++) {
        pSibling->keys[j] = pChild->keys[j + md];
        pSibling->pChildren[j] = pChild->pChildren[j + md];
    }

    // create space for pSibling in pParent->pChildren[]
    for (long j = pParent->nk; j >= i + 1; j--) {
        pParent->pChildren[j + 1] = pParent->pChildren[j];
    }
    // insert pSibling at index (i+1)
    pParent->pChildren[i + 1].child = pSibling;

    // create space for pChild->keys[md - 1] in pParent->keys[]
    for (long j = pParent->nk - 1; j >= i; j--) {
        pParent->keys[j + 1] = pParent->keys[j];
    }
    // insert pChild->keys[md-1] at index i
    pParent->keys[i] = pChild->keys[md - 1];

    // one more key in the parent node
    pParent->nk += 1;
    // only (md - 1) left in the child node
    pChild->nk = md - 1;

    // If it is leaf, update the linked list of leaf nodes.
    if (pChild->isLeaf) {
        pSibling->next = pChild->next;
        pChild->next = pSibling;
    }
    if constexpr (ENABLE_TEST_OUTPUT) {
        BPlusTreeGenOneImage(pBPlusTree, "BPlusTree", "images/BPlusTree", imgCount);
        imgCount++;
    }
}


void BPlusTreeNodeInsertNonFull(BPlusTree *pBPlusTree, BPlusTreeNode *pNode, BPlusTreeKeyTy k, BPlusTreeValueTy v) {
    assert(pNode);

    long i = 0;
    if (BPlusTreeNodeFindKeyInCurNode(pNode, k, i)) {
        return;
    }
    assert(i >= pNode->nk || pNode->keys[i] > k);
    if (pNode->isLeaf) {
        // create space when needed    
        for (long j = pNode->nk; j >= i; j--) {
            pNode->keys[j + 1] = pNode->keys[j];
            pNode->pChildren[j + 1] = pNode->pChildren[j];
        }
        pNode->keys[i] = k;
        pNode->pChildren[i].value = v;
        pNode->nk++;
    } else {        
        if (BPlusTreeNodeIsFull(pNode->pChildren[i].child)) {
            BPlusTreeNodeSplitFullChild(pBPlusTree, pNode, i, pNode->pChildren[i].child);
            /*
                After split, pNode->keys[i] has been changed. 
             */
            if (pNode->keys[i] == k) {
                return;
            }
            // See which child to follow.
            if (pNode->keys[i] < k) {
                i++;
            }            
        }
        BPlusTreeNodeInsertNonFull(pBPlusTree, pNode->pChildren[i].child, k, v);
    }
}

////////////////////// delete() ///////////////////////////////////////////////////////////////////////

/*
    Delete pNode->keys[i] in a leaf node.

    (1) If it has a parent node, to make sure there are more than (md - 1) keys left, 

        BPlusTreeNodeFill() is called when necessary while traversing a B+ tree from the root to the leaf.
    
    (2) If it is the root node,
        no constraint on the number of keys in the root node.

 */
void BPlusTreeNodeDeleteFromLeafNode(BPlusTreeNode *pNode, long i) {
    assert(pNode->isLeaf);
    // FIXME: B+ Tree
    for (long j = i + 1; j <= pNode->nk; j++) {
        pNode->keys[j - 1] = pNode->keys[j];
        pNode->pChildren[j - 1] = pNode->pChildren[j];
    }
    pNode->nk--;
}

/*
    Delete pNode->keys[i] when pNode is not a leaf.

    (1) Replace pNode->keys[i] with its predecessor in traversal if pNode->pChildren[i] has at least md keys.

    (2) Replace pNode->keys[i] with its successor in traversal if pNode->pChildren[i+1] has at least md keys.

    (3) If both (1) and (2) fail, merge pNode->pChildren[i] and pNode->pChildren[i + 1].
        Then recursively delete the key from pNode->pChildren[i].
 */
void BPlusTreeNodeDeleteFromNonLeafNode(BPlusTreeNode *pNode, long i) {
    assert(!pNode->isLeaf);

    BPlusTreeKeyTy k = pNode->keys[i];
    long md = pNode->md;

    if (pNode->pChildren[i].child->nk >= md) {
        BPlusTreeNode *predNode = BPlusTreeNodeGetPredecessor(pNode, i);
        BPlusTreeKeyTy predKey = predNode->keys[predNode->nk - 1];
        pNode->keys[i] = predKey;
        UpdateExtraSlotInLeaf(pNode, i, predNode->pChildren[predNode->nk - 1].value);
        BPlusTreeNodeDelete(pNode->pChildren[i].child, predKey);
    } else if (pNode->pChildren[i + 1].child->nk >= md) {
        BPlusTreeNode *succNode = BPlusTreeNodeGetSuccessor(pNode, i);
        BPlusTreeKeyTy succKey = succNode->keys[0];
        pNode->keys[i] = succKey;
        UpdateExtraSlotInLeaf(pNode, i, succNode->pChildren[0].value);
        BPlusTreeNodeDelete(pNode->pChildren[i + 1].child, succKey);
    } else {
        // Merge pNode->pChildren[i], pNode->keys[i], and pNode->pChildren[i+1]
        BPlusTreeNodeMerge(pNode, i);
        // the key k is now in pNode->pChildren[i]
        BPlusTreeNodeDelete(pNode->pChildren[i].child, k);
    }
}

static void BPlusTreeNodeDelete(BPlusTreeNode *pNode, BPlusTreeKeyTy k) {
    long i = 0;
    if (BPlusTreeNodeFindKeyInCurNode(pNode, k, i)) {
        // k is at pNode->keys[i]
        if (pNode->isLeaf) {
            BPlusTreeNodeDeleteFromLeafNode(pNode, i);
        } else {
            BPlusTreeNodeDeleteFromNonLeafNode(pNode, i);
        }
    } else {
        // k is not in the current node pNode->keys[]
        if (pNode->isLeaf) {
            return;
        }
        // 
        long md = pNode->md;
        long last = (i == pNode->nk);
        //
        if (pNode->pChildren[i].child->nk < md) {
            BPlusTreeNodeFill(pNode, i);
        }
        // After BPlusTreeNodeFill(), pNode->nk (the number of keys in pNode) might change.
        // When merging two children, one key node in the parent node is also pulled down.
        if (last && i > pNode->nk) {
            BPlusTreeNodeDelete(pNode->pChildren[i - 1].child, k);
        } else {
            BPlusTreeNodeDelete(pNode->pChildren[i].child, k);
        }
    }
}

/*
    Return the predecessor of pNode->keys[i] in a BPlusTree
 */
static BPlusTreeNode * BPlusTreeNodeGetPredecessor(BPlusTreeNode *pNode, long i) {
    BPlusTreeNode *curNode = pNode->pChildren[i].child;
    while (!curNode->isLeaf) {
        // move to the right-most child
        curNode = curNode->pChildren[curNode->nk].child;
    }
    return curNode;
}

/*
    Return the successor of pNode->keys[i] in a BPlusTree
 */
static BPlusTreeNode *  BPlusTreeNodeGetSuccessor(BPlusTreeNode *pNode, long i) {
    BPlusTreeNode *curNode = pNode->pChildren[i + 1].child;
    while (! curNode->isLeaf) {
        // move to the left-most child
        curNode = curNode->pChildren[0].child;
    }
    return curNode;
}

/*
    Borrow one key from pNode->children[index - 1] to pNode->children[index].

    pNode:
                        keys[index - 1]              keys[index]
        pChildren[index-1]             pChildren[index]
          (pSibling)                     (pChild)
 */
static void BPlusTreeNodeBorrowFromPrevious(BPlusTreeNode *pNode, long index) {
    BPlusTreeNode *pChild = pNode->pChildren[index].child;
    BPlusTreeNode *pSibling = pNode->pChildren[index - 1].child;
    assert(pChild->isLeaf == pSibling->isLeaf);

    // Shift all elements one position to the right
    for (long i = pChild->nk; i >= 0; i--) {
        pChild->keys[i + 1] = pChild->keys[i];
        pChild->pChildren[i + 1] = pChild->pChildren[i];
    }
    // insert pNode->keys[index - 1] in pChild->keys[0]
    pChild->keys[0] = pNode->keys[index - 1];
    // insert pSibling->pChildren[pSibling->nk] in pChild->pChildren[0]
    pChild->pChildren[0] = pSibling->pChildren[pSibling->nk];

    // move pSibling->keys[pSibling->nk - 1] to pNode->keys[index - 1]
    pNode->keys[index - 1] = pSibling->keys[pSibling->nk - 1];
    //

    pChild->nk += 1;
    pSibling->nk -= 1;
}

/*
    Borrow one key from pNode->children[index + 1] to pNode->children[index].

    pNode:
                        keys[index]              keys[index + 1]
        pChildren[index]             pChildren[index + 1]
          (pChild)                     (pSibling)
 */
static void BPlusTreeNodeBorrowFromNext(BPlusTreeNode *pNode, long index) {
    BPlusTreeNode *pChild = pNode->pChildren[index].child;
    BPlusTreeNode *pSibling = pNode->pChildren[index + 1].child;
    // they are both internal or both leaf nodes
    assert(pChild->isLeaf == pSibling->isLeaf);

    // insert pNode->keys[index] the end of pChild->keys[]
    pChild->keys[pChild->nk] = pNode->keys[index];

    // move pSibling->keys[0] to pNode->keys[index]
    pNode->keys[index] = pSibling->keys[0];      

    /*
        If pChild is leaf, 
            save its ancestor's key and value.

        If it is internal, only pSibling->pChildren[0] needs to be saved,
            but the copy of  pSibling->keys[0] is redundant.
     */
    pChild->keys[pChild->nk + 1] = pSibling->keys[0];
    pChild->pChildren[pChild->nk + 1] = pSibling->pChildren[0];

    // remove slot 0 in its sibling
    for (long i = 1; i <= pSibling->nk; i++) {
        pSibling->pChildren[i - 1] = pSibling->pChildren[i];
        pSibling->keys[i - 1] = pSibling->keys[i];
    }

    pChild->nk += 1;
    pSibling->nk -= 1;    
}

/*
    Merge pNode->pChildren[index], pNode->keys[i], and  pNode->pChildren[index + 1] 
    into pNode->pChildren[index].

    pNode:
                        keys[index]              keys[index + 1]
        pChildren[index]             pChildren[index + 1]
          (pChild)                     (pSibling)    
 */
static void BPlusTreeNodeMerge(BPlusTreeNode *pNode, long index) {
    BPlusTreeNode *pChild = pNode->pChildren[index].child;
    BPlusTreeNode *pSibling = pNode->pChildren[index + 1].child;    
    long md = pChild->md;
    assert(pChild->isLeaf == pSibling->isLeaf);
    assert(pChild->nk == md - 1);

    // Insert pNode->keys[index] at the end of pChild->keys[]
    pChild->keys[md - 1] = pNode->keys[index];
    // Add pSibling->keys[] at the end of pChild->keys[]
    for (long i = 0; i <= pSibling->nk; i++) {
        pChild->keys[i + md] = pSibling->keys[i];
        pChild->pChildren[i + md] = pSibling->pChildren[i];
    }

    // delete pNode->keys[index]
    for (long i = index + 1; i <= pNode->nk; i++) {
        pNode->keys[i - 1] = pNode->keys[i];
    }
    // delete pNode->pChildren[index + 1]
    for (long i = index + 2; i <= pNode->nk; i++) {
        pNode->pChildren[i - 1] = pNode->pChildren[i];
    }
    // all the keys from pSibling + one key from pNode
    pChild->nk += pSibling->nk + 1;
    pNode->nk -= 1;
    // update the linked list of leaf nodes
    if (pSibling->isLeaf) {
        pChild->next = pSibling->next;
    }
    // Only free one node
    FreeOneNode(pSibling);
}

/*
    One key in the subtree pNode->pChildren[i] will be deleted.
    But pNode->pChildren[i] has only (m - 1) keys.
    Try one of the follow three ways to add more keys in pNode->pChildren[i].

    (1) Borrow from its prvious sibling pNode->pChildren[i - 1] when i > 0
    (2) Borrow from its next sibling pNode->pChildren[i + 1] when i < pNode->nk
    (3) If both (1) and (2) fail, 
        merge pNode->pChildren[i] and pNode->pChildren[i + 1] when i < pNode->nk
        or
        merge pNode->pChildren[i - 1] and pNode->pChildren[i] when i == pNode->nk
 */
static void BPlusTreeNodeFill(BPlusTreeNode *pNode, long i) {
    long md = pNode->md;
    if (i > 0 && (pNode->pChildren[i - 1].child->nk) >= md) {
        // pNode->pChildren[i - 1] has more than md - 1 keys
        BPlusTreeNodeBorrowFromPrevious(pNode, i);
    } else if (i < pNode->nk && (pNode->pChildren[i + 1].child->nk) >= md) {
        // pNode->pChildren[i + 1] has more than md - 1 keys
        BPlusTreeNodeBorrowFromNext(pNode, i);
    } else {
        if (i < pNode->nk ) {
            // merge pNode->pChildren[i] and pNode->pChildren[i + 1]
            BPlusTreeNodeMerge(pNode, i);
        } else {
            // merge pNode->pChildren[i-1] and pNode->pChildren[i]
            BPlusTreeNodeMerge(pNode, i - 1);
        }
    }
}

///////////////////////////////////// BPlusTree /////////////////////////////////////////////////////////////

std::unique_ptr<BPlusTree> CreateBPlusTree(long minDegree) {
    assert(minDegree > 0);
    return std::make_unique<BPlusTree>(minDegree);
}

BPlusTree::~BPlusTree() {
    ReleaseBPlusTreeNode(root);
}

void ReleaseBPlusTree(std::unique_ptr<BPlusTree> &pBPlusTree) {
    // The destructor ~BPlusTree() releases all the nodes
    pBPlusTree.reset();
}

/*
    A new key k is always inserted at the leaf node in a BPlusTree.
 */
void BPlusTreeInsert(BPlusTree *pBPlusTree, BPlusTreeKeyTy k, BPlusTreeValueTy v) {
    if (pBPlusTree->root == nullptr) {
        pBPlusTree->root = CreateBPlusTreeNode(pBPlusTree->minDegree, true);
        pBPlusTree->root->keys[0] = k;
        pBPlusTree->root->pChildren[0].value = v;
        //
        pBPlusTree->root->keys[1] = UNUSED_SLOT_KEY_VALUE;
        pBPlusTree->root->pChildren[1].value = UNUSED_SLOT_KEY_VALUE;        
        pBPlusTree->root->nk++;
    } else {
        
        if (BPlusTreeNodeIsFull(pBPlusTree->root)) {
            BPlusTreeNode *newRoot = CreateBPlusTreeNode(pBPlusTree->minDegree, false);
            newRoot->pChildren[0].child = pBPlusTree->root;

            pBPlusTree->root = newRoot;

            if constexpr (ENABLE_TEST_OUTPUT) {
                BPlusTreeGenOneImage(pBPlusTree, "BPlusTree", "images/BPlusTree", imgCount);
                imgCount++;
            }

            BPlusTreeNodeSplitFullChild(pBPlusTree, newRoot, 0, newRoot->pChildren[0].child);
            long i = 0;        
            if (newRoot->keys[0] == k) {
                return;
            }    
            // After split, see which child to follow
            if (newRoot->keys[0] < k) {
                i++;
            }
             
            BPlusTreeNodeInsertNonFull(pBPlusTree, newRoot->pChildren[i].child, k, v);
            // pBPlusTree->root = newRoot;
        } else {
            BPlusTreeNodeInsertNonFull(pBPlusTree, pBPlusTree->root, k, v);
        }
    }
    if constexpr (ENABLE_TEST_OUTPUT) {
        BPlusTreeGenOneImage(pBPlusTree, "BPlusTree", "images/BPlusTree", imgCount);
        imgCount++;
    }
}

void BPlusTreeTraverse(BPlusTree *pBPlusTree) {
    if (pBPlusTree) {
        BPlusTreeNodeTraverse(pBPlusTree->root);
        if constexpr (ENABLE_TEST_OUTPUT) {
            printf("\n");
        }
    }
}

BPlusTreeNode * BPlusTreeSearch(BPlusTree *pBPlusTree, BPlusTreeKeyTy k, BPlusTreeValueTy *pVal) {
    if (pBPlusTree->root) {
        return BPlusTreeNodeSearch(pBPlusTree->root, k, pVal);
    } else {
        return nullptr;
    }
}

void BPlusTreeDelete(BPlusTree *pBPlusTree, BPlusTreeKeyTy k) {
    if (pBPlusTree->root == nullptr) {
        return;
    }
    BPlusTreeNodeDelete(pBPlusTree->root, k);

    if (pBPlusTree->root->nk == 0) {
        if constexpr (ENABLE_TEST_OUTPUT) {
            BPlusTreeGenOneImage(pBPlusTree, "BPlusTree", "images/BPlusTree", imgCount);
            imgCount++;
        }
        BPlusTreeNode *tmp = pBPlusTree->root;
        if (pBPlusTree->root->isLeaf) {
            pBPlusTree->root = nullptr;
        } else {
            pBPlusTree->root = pBPlusTree->root->pChildren[0].child;
        }
        // Only free one node
        FreeOneNode(tmp);
    }
    if constexpr (ENABLE_TEST_OUTPUT) {
        BPlusTreeGenOneImage(pBPlusTree, "BPlusTree", "images/BPlusTree", imgCount);
        imgCount++;
    }
}

/*  
    Visit the linked list of leaf nodes.   
    Output the key-value pairs where the keys are in [startKey, endKey]
 */
void BPlusTreeRangeQuery(BPlusTree *pBPlusTree, BPlusTreeKeyTy startKey, BPlusTreeKeyTy endKey) {
    BPlusTreeNode *curNode = pBPlusTree->root;
    if (!curNode) {
        return;
    }
    // find the leaf node which contains a key larger than or equal to startKey.
    while (!curNode->isLeaf) {
        long i = 0;
        while (i < curNode->nk && curNode->keys[i] < startKey) {
            i++;
        }
        curNode = curNode->pChildren[i].child;        
    }
    
    // set to true when a key larger than endKey is met (the C version uses 'goto func_exit')
    bool done = false;
    while (curNode && !done) {
        assert(curNode->isLeaf);
        // the last leaf node does not have the extra slot
        long lastIndex = (curNode->next) ? curNode->nk : (curNode->nk - 1);
        for (long i = 0; i <= lastIndex; i++) {
            BPlusTreeKeyTy k = curNode->keys[i];
            if (k > endKey) {
                done = true;
                break;
            }
            if (k >= startKey && k <= endKey) {
                BPlusTreeValueTy v = GetValue(curNode, i);
                PrintKV(k, v);                
            }
        }
        curNode = curNode->next;
    }

    if constexpr (ENABLE_TEST_OUTPUT) {
        printf("\n");
    }
}
