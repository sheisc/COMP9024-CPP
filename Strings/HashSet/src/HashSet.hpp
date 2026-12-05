#ifndef HASHSET_HPP
#define HASHSET_HPP

#include <memory>
#include <string>
#include <vector>

using HashSetKeyTy = std::string;

class HashSet {
public:
    // CreateHashSet()
    HashSet();
    // ReleaseHashSet(): the destructor releases all the bucket entries (RAII)
    ~HashSet();

    HashSet(const HashSet &) = delete;
    HashSet &operator=(const HashSet &) = delete;

    // test whether a HashSet contains a key
    bool Contains(const HashSetKeyTy &key) const;

    // insert a key
    void Insert(const HashSetKeyTy &key);

    // delete a key
    void Delete(const HashSetKeyTy &key);

    double LoadFactor() const;

    // Save the HashSet in a *.dot file
    void ToDot(const std::string &filePath, const std::string &graphName) const;

    void GenOneImage(const std::string &graphName, const std::string &fileName, long seqNo) const;

private:
    struct BucketEntry {
        HashSetKeyTy key;
        std::unique_ptr<BucketEntry> next;

        explicit BucketEntry(const HashSetKeyTy &k): key(k) {}
    };

    void Resize();

    /*
                             ------------------------
                                buckets[capacity-1]    ---->  BucketEntry  ----> ....   ---> BucketEntry
                                buckets[capacity-2]
                                     ...
            buckets   ---->     buckets[0]             ---->  BucketEntry  ----> ....   ---> BucketEntry
                             ------------------------
                              std::vector of (owning) pointers on the heap
     */
    std::vector<std::unique_ptr<BucketEntry>> buckets;
    // the number of slots/buckets in the HashSet
    int capacity;
    // the number of keys in the HashSet
    int n;
};

#endif
