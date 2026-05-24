#include <iostream>
#include <vector>
#include <list>

using namespace std;

template <typename T>
class HashTable {
private:
    vector<list<T>> table;
    int tableSize;
    int elementCount;

    int getHash(const T& key) const {
        return hash<T>{}(key) % tableSize;
    }

public:
    class Iterator {
    private:
        typename vector<list<T>>::iterator bucketIt;
        typename list<T>::iterator elementIt;
        typename vector<list<T>>::iterator endBucketIt;

        void findNext() {
            while (bucketIt != endBucketIt && elementIt == bucketIt->end()) {
                ++bucketIt;
                if (bucketIt != endBucketIt) {
                    elementIt = bucketIt->begin();
                }
            }
        }

    public:
        Iterator(typename vector<list<T>>::iterator bIt, typename vector<list<T>>::iterator eBIt) : bucketIt(bIt), endBucketIt(eBIt) {
            if (bucketIt != endBucketIt) {
                elementIt = bucketIt->begin();
                findNext();
            }
        }

        const T& operator*() {
            return *elementIt;
        }

        Iterator& operator++() {
            if (elementIt != bucketIt->end()) {
                ++elementIt;
            }
            findNext();
            return *this;
        }

        bool operator==(const Iterator& other) {
            if (bucketIt != other.bucketIt) return false;
            if (bucketIt == endBucketIt) return true;
            return elementIt == other.elementIt;
        }

        bool operator!=(const Iterator& other) {
            return !(*this == other);
        }
    };


    HashTable(int size = 10) : tableSize(size), elementCount(0) {
        table.resize(tableSize);
    }

    void add(T key) {
        if (contains(key)) return;

        int index = getHash(key);
        table[index].push_back(key);
        elementCount++;
    }

    void remove(T key) {
        int index = getHash(key);
        auto& bucket = table[index];

        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (*it == key) {
                bucket.erase(it);
                elementCount--;
                return;
            }
        }
    }

    bool contains(T key) {
        int index = getHash(key);
        for (const auto& item : table[index]) {
            if (item == key) {
                return true;
            }
        }
        return false;
    }

    void makeEmpty() {
        for (auto& bucket : table) {
            bucket.clear();
        }
        elementCount = 0;
    }

    bool isEmpty() const {
        return elementCount == 0;
    }

    Iterator begin() { return Iterator(table.begin(), table.end()); }
    Iterator end() { return Iterator(table.end(), table.end()); }
};