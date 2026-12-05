#ifndef HASHMAP_HPP
#define HASHMAP_HPP

#include <memory>
#include <string>
#include <vector>

using HashMapKeyTy = std::string;
using HashMapValueTy = std::string;

class HashMap {
public:
    // CreateHashMap()
    HashMap();
    // ReleaseHashMap(): the destructor releases all the bucket entries (RAII)
    ~HashMap();

    HashMap(const HashMap &) = delete;
    HashMap &operator=(const HashMap &) = delete;

    // insert or update a key-value pair in a HashMap
    void Put(const HashMapKeyTy &key, const HashMapValueTy &value);

    // get the value associated with a key (nullptr if not found)
    const HashMapValueTy *Get(const HashMapKeyTy &key) const;

    // delete a key-value pair
    void Delete(const HashMapKeyTy &key);

    double LoadFactor() const;

    // Save the HashMap in a *.dot file
    void ToDot(const std::string &filePath, const std::string &graphName) const;

    void GenOneImage(const std::string &graphName, const std::string &fileName, long seqNo) const;

private:
    struct BucketEntry {
        HashMapKeyTy key;
        HashMapValueTy value;
        std::unique_ptr<BucketEntry> next;

        BucketEntry(const HashMapKeyTy &k, const HashMapValueTy &v): key(k), value(v) {}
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
    // the number of slots/buckets in the HashMap
    int capacity;
    // the number of key-value pairs in the HashMap
    int n;
};

#endif
