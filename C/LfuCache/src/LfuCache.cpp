#include <cstdio>
#include <cassert>
#include <cstddef>      // offsetof()
#include <type_traits>  // std::remove_reference_t

#include "LfuCache.hpp"

// doubly linked node: ListHead is declared in LfuCache.hpp

// Node in the Lfu list
struct LfuNode {
    ListHead lfuLink;          // to form the Lfu List, in ascending order of frequency
    ListHead listWithSameFreq; // head node of the list with the same frequency
    long n;                           // number of nodes in listWithSameFreq
    long freq;
};

// ItemNode, which is in both a hashtable bucket and the listWithSameFreq
struct ItemNode {
    long key;
    long value;
    long freq;                  // access frequency, increase by 1 after put() and get()

    ListHead bucketLink; // in the hash bucket
    ListHead freqLink;   // in the the list which has nodes with the same frequency

    LfuNode *pLfuNode;   // points to the Lfu node which contains the listWithSameFreq
};

// LfuCache: Doubly linked list + Hashtable, declared as a class in LfuCache.hpp

/*
    @ptr points to a @member field in a struct @type.
    This macro returns the pointer to the struct object which contains the @member field.
 */
#define container_of(ptr, type, member) ((type *)((char *)(ptr) - offsetof(type, member)))

/*
    @pList is the head node of a doubly linked list.
    @member is the field name in a struct ST. 
    Both @pCur and @pNext are pointers pointing to ST.
    So, the type of the struct ST is std::remove_reference_t<decltype(*(pCur))>.
    (In C, we used the GCC extension __typeof(*(pCur)).)

    This macro allows deletion of the current node when traversing the doubly linked list.
 */
#define ENTRY_TYPE(pCur) std::remove_reference_t<decltype(*(pCur))>

#define for_each_entry_safe(pCur, pNext, pList, member)                           \
    for ((pCur) = container_of((pList)->next, ENTRY_TYPE(pCur), member),         \
        (pNext) = container_of(((pCur)->member).next, ENTRY_TYPE(pCur), member); \
         &((pCur)->member) != (pList);                                            \
         (pCur) = (pNext), (pNext) = container_of((pNext)->member.next, ENTRY_TYPE(pCur), member))

/*
    Init the doubly linked list
 */
static void InitListHead(ListHead *list) {
    list->prev = list;
    list->next = list;
}

/*
    Test whether @pEntry is the tail node of the list.
 */
static bool IsTailNode(ListHead *list, ListHead *pEntry) {
    return pEntry->next == list;
}

// static int IsFrontNode(ListHead *list, ListHead *pEntry) {
//     return pEntry == list->next;
// }

/*
    Insert pNode in the middle of prev and next
 */
static void InsertNode(ListHead *prev, ListHead *pNode, ListHead *next) {
    prev->next = pNode;
    pNode->prev = prev;
    next->prev = pNode;
    pNode->next = next;
}

/*
    list points to the head node.
    pNode is the node to be inserted into the front of the list
 */
static void AddToFront(ListHead *list, ListHead *pNode) {
    InsertNode(list, pNode, list->next);
}

static void AddToTail(ListHead *list, ListHead *pNode) {
    InsertNode(list->prev, pNode, list);
}

/*
    Remove the node from the list
 */
static void RemoveFromList(ListHead *pNode) {
    pNode->prev->next = pNode->next;
    pNode->next->prev = pNode->prev;
}

/*
    Create the LfuCache: doubly linked list + hashtable
 */
LfuCache::LfuCache(long capacity): capacity(capacity), num_of_keys(0), buckets(capacity) {
    assert(capacity > 0);
    InitListHead(&lfuList);
    for (long i = 0; i < capacity; i++) {
        InitListHead(&buckets[i]);
    }
}

/*
    Release the LfuCache:
    (1) Free all ItemNodes.
    (2) Free all LfuNodes in the lfuList.
 */
LfuCache::~LfuCache() {
    LfuNode *pCurLfuNode, *pNextLfuNode;
    ListHead *plfuList = &lfuList;
    //
    for_each_entry_safe(pCurLfuNode, pNextLfuNode, plfuList, lfuLink) {
        RemoveFromList(&pCurLfuNode->lfuLink);
        //
        ItemNode *pCurItemNode, *pNextItemNode;
        ListHead *pListWithSameFreq = &pCurLfuNode->listWithSameFreq;
        for_each_entry_safe(pCurItemNode, pNextItemNode, pListWithSameFreq, freqLink) {
            RemoveFromList(&pCurItemNode->freqLink);
            delete pCurItemNode;
        }

        delete pCurLfuNode;
    }
}

// TBD: a better hash function needed
static long GetHashValue(long key) {
    return key;
}

/*
    Create a LfuNode, which is a node in the lfuList.
    Each lfuNode itself has a list which contains the ItemNodes with the same access frequency.
 */
static LfuNode *CreateLfuNode(long freq) {
    // value-initialization: all fields are zeroed, like memset() in C
    LfuNode *newLfuNode = new LfuNode{};
    newLfuNode->freq = freq;
    newLfuNode->n = 0;
    InitListHead(&newLfuNode->lfuLink);
    InitListHead(&newLfuNode->listWithSameFreq);
    return newLfuNode;
}

/*
    Add a new ItemNode into the LfuCache.
    (1) Insert it at the front of the listWithSameFreq where freq is 1.
    (2) Insert it at the front of its corresponding hashtable bucket.
 */
void LfuCache::AddNewItemNode(long key, long value, LfuNode *pLfuNode) {
    ItemNode *pItemNode = new ItemNode{};
    pItemNode->key = key;
    pItemNode->value = value;
    pItemNode->freq = 1;
    pItemNode->pLfuNode = pLfuNode;
    
    AddToFront(&pLfuNode->listWithSameFreq, &pItemNode->freqLink);
    pLfuNode->n++;
    assert(pLfuNode->freq == 1);
    long i = GetHashValue(key) % capacity;
    AddToFront(&buckets[i], &pItemNode->bucketLink);
    num_of_keys++;
}

/*
    Increase the access frequency fo pCur by 1. 
    Remove it from its current listWithSameFreq. 
    Move it to the listWithSameFreq which has the frequency (old freq of pCur + 1).
    Create a new LfuNode if needed.
 */
static void UpdateLfuList(ListHead *lfuList, ItemNode *pCur) {
    // curList is the head node of the list with the same frequency
    LfuNode *pCurLfuNode = pCur->pLfuNode;
    LfuNode *pNextLfuNode = nullptr;
    if (!IsTailNode(lfuList, &pCurLfuNode->lfuLink)) {
        pNextLfuNode = container_of((pCurLfuNode->lfuLink.next), LfuNode, lfuLink);
    }

    pCur->freq++;
    RemoveFromList(&pCur->freqLink);
    pCurLfuNode->n--;
    if (pCurLfuNode->n == 0) {
        RemoveFromList(&pCurLfuNode->lfuLink);
        delete pCurLfuNode;
    }

    if (pNextLfuNode && pNextLfuNode->freq == pCur->freq) {
        AddToFront(&pNextLfuNode->listWithSameFreq, &pCur->freqLink);
        pNextLfuNode->n++;
    } else {
        LfuNode *newLfuNode = CreateLfuNode(pCur->freq);
        AddToFront(&newLfuNode->listWithSameFreq, &pCur->freqLink);
        newLfuNode->n++;
        if (pNextLfuNode) {
            InsertNode(pNextLfuNode->lfuLink.prev, &newLfuNode->lfuLink, &pNextLfuNode->lfuLink);
        } else {
            AddToTail(lfuList, &newLfuNode->lfuLink);
        }
    }
}

/*
    Remove one ItemNode from the cache.
    (1) Remove it from the listWithSameSeq. 
    (2) Remove it from the hashtable bucket.
 */
void LfuCache::RemoveOneKeyFromCache()
{
    // the first LfuNode in Lfulist, in ascending order by frequency
    LfuNode *pCurLfuNode = container_of(lfuList.next, LfuNode, lfuLink);
    // the last item in the list with the same frequency
    ItemNode *pItemNode = container_of(pCurLfuNode->listWithSameFreq.prev, ItemNode, freqLink);

    RemoveFromList(&pItemNode->bucketLink);
    RemoveFromList(&pItemNode->freqLink);
    pCurLfuNode->n--;
    if (pCurLfuNode->n == 0) {
        RemoveFromList(&pCurLfuNode->lfuLink);
        delete pCurLfuNode;
    }
    delete pItemNode;
    num_of_keys--;
}

/*
    Print the lfuList in the Lfu Cache.

    TBD: print the hashtable.
 */
void LfuCache::Print(const char *info) {
    LfuNode *pCurLfuNode, *pNextLfuNode;
    ListHead *plfuList = &lfuList;
    // "PrintLfuCache" was the value of __FUNCTION__ in the C version
    std::printf("\n\n\n--------  %s(): %s -----------\n\n", "PrintLfuCache", info);
    //
    for_each_entry_safe(pCurLfuNode, pNextLfuNode, plfuList, lfuLink) {    
        std::printf("\t ======  freq = %ld, n = %ld ====== \n\n", pCurLfuNode->freq, pCurLfuNode->n);    
        //
        ItemNode *pCurItemNode, *pNextItemNode;
        ListHead *pListWithSameFreq = &pCurLfuNode->listWithSameFreq;
        for_each_entry_safe(pCurItemNode, pNextItemNode, pListWithSameFreq, freqLink) {
            std::printf("\t\t key = %ld, value = %ld\n", pCurItemNode->key, pCurItemNode->value);              
        }
    }
}

/*
    Put a pair of (key, value) into the hashtable. 
    If @key exists, both its value and access frequency are updated. 

    If the cache is full, remove one ItemNode which has the least access frequency. 
    If there is a tie, remove the Tail node (least recently used) in the listWithSameFreq.

    Add new ItemNode and update the lfuList. 
 */
void LfuCache::Put(long key, long value) {
    long index = GetHashValue(key) % capacity;

    ItemNode *pCur, *pNext;
    ListHead *pList = &buckets[index];
    //
    for_each_entry_safe(pCur, pNext, pList, bucketLink) {
        if (pCur->key == key) {
            pCur->value = value;
            UpdateLfuList(&lfuList, pCur);
            return;
        }
    }

    if (num_of_keys == capacity) {
        // remove one node from the cache
        RemoveOneKeyFromCache();
    }

    LfuNode *pLfuNode = nullptr;
    if (num_of_keys > 0) {
        pLfuNode = container_of(lfuList.prev, LfuNode, lfuLink);
        if (pLfuNode->freq != 1) {
            pLfuNode = nullptr;
        }
    }
    // If there is no LfuNode which has the frequency 1
    if (pLfuNode == nullptr) {
        pLfuNode = CreateLfuNode(1);
        AddToFront(&lfuList, &pLfuNode->lfuLink);
    }
    AddNewItemNode(key, value, pLfuNode);
}

/*
    If found
        value = foundValue
        update the access frequency.
        return true
    else
        return false
 */
bool LfuCache::Get(long key, long &value) {
    long index = GetHashValue(key) % capacity;

    ItemNode *pCur, *pNext;
    ListHead *pList = &buckets[index];
    //
    for_each_entry_safe(pCur, pNext, pList, bucketLink) {
        if (pCur->key == key) {
            UpdateLfuList(&lfuList, pCur);
            value = pCur->value;
            return true;
        }
    }    
    return false;
}

