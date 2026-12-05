#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include <utility>
#include "HashMap.hpp"

constexpr int BUCKET_COUNT = 2;

constexpr double LOAD_FACTOR_THRESHOLD = 0.75;

/////////////////////////////// Both key and value are strings ///////////////////////////////////////////////

/*
    In C, we needed CopyKey()/ReleaseKey()/CopyValue()/ReleaseValue() to manage the heap space of the strings.
    In C++, std::string copies and releases its heap space automatically (RAII).
 */

static bool IsEqual(const HashMapKeyTy &k1, const HashMapKeyTy &k2) {
    return k1 == k2;
}

static const std::string &KeyToString(const HashMapKeyTy &key) {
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

HashMap::HashMap(): buckets(BUCKET_COUNT), capacity(BUCKET_COUNT), n(0) {
}

HashMap::~HashMap() {
    for (auto &bucket : buckets) {
        // Release the elements in each bucket iteratively (avoid deep recursion of unique_ptr destructors)
        std::unique_ptr<BucketEntry> current = std::move(bucket);
        while (current) {
            current = std::move(current->next);
        }
    }
}

void HashMap::Resize() {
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

double HashMap::LoadFactor() const {
    assert(capacity > 0);
    double loadFactor = static_cast<double>(n) / capacity;
    return loadFactor;
}

// insert or update a key-value pair in a HashMap
void HashMap::Put(const HashMapKeyTy &key, const HashMapValueTy &value) {
    unsigned int index = GetHash(key) % capacity;
    BucketEntry *current = buckets[index].get();

    // Update the value if its key already exists
    while (current != nullptr) {
        if (IsEqual(current->key, key)) {
            // std::string releases the old value and copies the new one
            current->value = value;
            return;
        }
        current = current->next.get();
    }

    // Add a key-value pair
    auto pEntry = std::make_unique<BucketEntry>(key, value);
    // add the entry at the front of the bucket
    pEntry->next = std::move(buckets[index]);
    buckets[index] = std::move(pEntry);
    //increase the number of key-value pairs
    n++;

    // Test whether we need to resize the HashMap for better performance
    if (LoadFactor() >= LOAD_FACTOR_THRESHOLD) {
        Resize();
    }
}

// get the value associated with a key
const HashMapValueTy *HashMap::Get(const HashMapKeyTy &key) const {
    unsigned int index = GetHash(key) % capacity;
    const BucketEntry *current = buckets[index].get();

    while (current != nullptr) {
        if (IsEqual(current->key, key)) {
            return &current->value;
        }
        current = current->next.get();
    }
    // Not found
    return nullptr;
}

// delete a key-value pair
void HashMap::Delete(const HashMapKeyTy &key) {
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
            // decrease the number of key-value pairs
            n--;
            return;
        }
        link = &current->next;
    }
}

//////////////////////////// HashMap2Dot ////////////////////////////////////////

void HashMap::GenOneImage(const std::string &graphName, const std::string &fileName, long seqNo) const {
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
    digraph OurHashMap {
    "HashMap_c=8_n=3"
    "HashMap_c=8_n=3" -> {"ear"} [label="0"]
    "HashMap_c=8_n=3" -> {"apply"} [label="6"]
    "apply" -> {"ape"}
    }
 */
void HashMap::ToDot(const std::string &filePath, const std::string &graphName) const {

    std::ofstream dotFile(filePath);
    /*
        FIXME:  check sanity of the parameters.
     */
    if (dotFile) {
        const std::string edgeConnectorStr = "->";
        const std::string mapNode = "\"HashMap_c=" + std::to_string(capacity) + "_n=" + std::to_string(n) + "\"";
        dotFile << "digraph " << graphName << " {\n";
        // Node for the whole HashMap
        dotFile << mapNode << "\n";
        for (int i = 0; i < capacity; i++) {
            if (buckets[i]) {
                dotFile << mapNode << " " << edgeConnectorStr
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
