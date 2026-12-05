#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include <utility>
#include "HashSet.hpp"

constexpr int BUCKET_COUNT = 2;

constexpr double LOAD_FACTOR_THRESHOLD = 0.75;

/////////////////////////////// key strings ///////////////////////////////////////////////

/*
    In C, we needed CopyKey()/ReleaseKey() to manage the heap space of the strings.
    In C++, std::string copies and releases its heap space automatically (RAII).
 */

static bool IsEqual(const HashSetKeyTy &k1, const HashSetKeyTy &k2) {
    return k1 == k2;
}

static const std::string &KeyToString(const HashSetKeyTy &key) {
    return key;
}
/*
    For more about hash functions, please refer to

        https://cseweb.ucsd.edu/~kube/cls/100/Lectures/lec16/lec16.html
 */
static unsigned int GetHash(const std::string &key) {
    unsigned int sum = 0;
    for (char ch : key) {
        sum += static_cast<unsigned char>(ch);
    }
    return sum;
}

///////////////////////////////////////////////////////////////////////////////////

HashSet::HashSet(): buckets(BUCKET_COUNT), capacity(BUCKET_COUNT), n(0) {
}

HashSet::~HashSet() {
    for (auto &bucket : buckets) {
        // Release the elements in each bucket iteratively (avoid deep recursion of unique_ptr destructors)
        std::unique_ptr<BucketEntry> current = std::move(bucket);
        while (current) {
            current = std::move(current->next);
        }
    }
}

void HashSet::Resize() {
    int newCapacity = capacity * 2;
    assert(newCapacity > capacity);
    std::vector<std::unique_ptr<BucketEntry>> newBuckets(newCapacity);

    // move the existing bucket entries
    for (int i = 0; i < capacity; i++) {
        std::unique_ptr<BucketEntry> current = std::move(buckets[i]);
        while (current != nullptr) {
            std::unique_ptr<BucketEntry> tmp = std::move(current);
            // rehash the element into a larger table.
            unsigned int index = GetHash(tmp->key) % newCapacity;
            current = std::move(tmp->next);
            // insert the BucketEntry at the head of the linked list pointed to by newBuckets[index]
            tmp->next = std::move(newBuckets[index]);
            newBuckets[index] = std::move(tmp);
        }
    }
    // the old buckets are released when replaced
    buckets = std::move(newBuckets);
    capacity = newCapacity;
}

double HashSet::LoadFactor() const {
    assert(capacity > 0);
    double loadFactor = static_cast<double>(n) / capacity;
    return loadFactor;
}

// insert a key in a HashSet
void HashSet::Insert(const HashSetKeyTy &key) {
    unsigned int index = GetHash(key) % capacity;
    const BucketEntry *current = buckets[index].get();

    while (current != nullptr) {
        // Do nothing if the key exists
        if (IsEqual(current->key, key)) {
            return;
        }
        current = current->next.get();
    }

    // Add a key
    auto pEntry = std::make_unique<BucketEntry>(key);
    // add the entry at the front of the bucket
    pEntry->next = std::move(buckets[index]);
    buckets[index] = std::move(pEntry);
    //increase the number of keys
    n++;

    // Test whether we need to resize the HashSet for better performance
    if (LoadFactor() >= LOAD_FACTOR_THRESHOLD) {
        Resize();
    }
}

// test whether the HashSet contains the key
bool HashSet::Contains(const HashSetKeyTy &key) const {
    unsigned int index = GetHash(key) % capacity;
    const BucketEntry *current = buckets[index].get();

    while (current != nullptr) {
        if (IsEqual(current->key, key)) {
            return true;
        }
        current = current->next.get();
    }
    // Not found
    return false;
}

// delete a key
void HashSet::Delete(const HashSetKeyTy &key) {
    unsigned int index = GetHash(key) % capacity;
    /*
        link refers to either buckets[index] (current is the first element)
        or prev->next (current is not the first element).
     */
    std::unique_ptr<BucketEntry> *link = &buckets[index];

    while (*link != nullptr) {
        BucketEntry *current = link->get();
        if (IsEqual(current->key, key)) {
            // unlink current; the old *link (i.e., current) is released automatically
            *link = std::move(current->next);
            // decrease the number of keys
            n--;
            return;
        }
        link = &current->next;
    }
}

//////////////////////////// HashSet2Dot ////////////////////////////////////////

void HashSet::GenOneImage(const std::string &graphName, const std::string &fileName, long seqNo) const {
    char seq[32] = {0};
    std::snprintf(seq, sizeof(seq), "_%04ld", seqNo);

    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    ToDot(dotFileName, graphName);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //std::printf("%s\n", command.c_str());

    // Execute the command in a child process (fork() + exec() on Linux)
    std::system(command.c_str());
}

/*
    digraph OurHashSet {
    "HashSet_c=8_n=3"
    "HashSet_c=8_n=3" -> {"ear"} [label="0"]
    "HashSet_c=8_n=3" -> {"apply"} [label="6"]
    "apply" -> {"ape"}
    }
 */
void HashSet::ToDot(const std::string &filePath, const std::string &graphName) const {

    std::ofstream dotFile(filePath);
    /*
        FIXME:  check sanity of the parameters.
     */
    if (dotFile) {
        const std::string edgeConnectorStr = "->";
        const std::string setNode = "\"HashSet_c=" + std::to_string(capacity) + "_n=" + std::to_string(n) + "\"";
        dotFile << "digraph " << graphName << " {\n";
        // Node for the whole HashSet
        dotFile << setNode << "\n";
        for (int i = 0; i < capacity; i++) {
            if (buckets[i]) {
                dotFile << setNode << " " << edgeConnectorStr
                        << " {\"" << KeyToString(buckets[i]->key) << "\"} [label=\"" << i << "\"]\n";
                const BucketEntry *next = buckets[i]->next.get();
                const BucketEntry *current = buckets[i].get();
                while (next) {
                    dotFile << "\"" << KeyToString(current->key) << "\" " << edgeConnectorStr
                            << " {\"" << KeyToString(next->key) << "\"}\n";
                    current = next;
                    next = current->next.get();
                }
            }
        }
        dotFile << "}\n";
    }
}
