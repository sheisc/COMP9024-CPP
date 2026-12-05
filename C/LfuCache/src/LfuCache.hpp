#ifndef LFU_CACHE_HPP
#define LFU_CACHE_HPP

#include <vector>

// doubly linked node (an intrusive list link, embedded in other structs)
struct ListHead {
    ListHead *prev;
    ListHead *next;
};

struct ItemNode;
struct LfuNode;

// LfuCache: Doubly linked list + Hashtable
class LfuCache {
public:
    // CreateLfuCache()
    explicit LfuCache(long capacity);
    // ReleaseLfuCache()
    ~LfuCache();

    // The cache owns raw nodes, so copying is disabled.
    LfuCache(const LfuCache &) = delete;
    LfuCache &operator=(const LfuCache &) = delete;

    // LfuCachePut()
    void Put(long key, long value);
    // LfuCacheGet(): returns true if found, and the value is stored in 'value'
    bool Get(long key, long &value);
    // PrintLfuCache()
    void Print(const char *info);

private:
    void AddNewItemNode(long key, long value, LfuNode *pLfuNode);
    void RemoveOneKeyFromCache();

    long capacity;              // the capacity of the LfuCache
    long num_of_keys;           // the current number of keys stored in the LfuCache

    ListHead lfuList;               // the least frequently used list, each entry of which is a listWithSameFreq.
    std::vector<ListHead> buckets;  // buckets of hastable. TBD: Its size should be determined by loadfactor.
};

#endif
