#ifndef HASH_MAP_H
#define HASH_MAP_H

#include "movie.h"

// Linked list node for separate chaining collision resolution
struct HashNode {
    Movie data;
    HashNode* next;

    HashNode(const Movie& m) : data(m), next(nullptr) {}
};

// DS3 (Optimized): Custom Hash Map with separate chaining keyed by Movie_ID
class MovieHashMap {
private:
    HashNode** buckets;
    int tableSize;
    int itemCount;

    // Multiplicative hash function for uniform bucket distribution
    int hashFunction(int id) const {
        unsigned int h = static_cast<unsigned int>(id) * 2654435761u;
        return static_cast<int>(h % static_cast<unsigned int>(tableSize));
    }

public:
    // Prime-ish large bucket count keeps load factor low up to 100k records
    MovieHashMap(int size = 100003) : tableSize(size), itemCount(0) {
        buckets = new HashNode*[tableSize];
        for (int i = 0; i < tableSize; i++) {
            buckets[i] = nullptr;
        }
    }

    ~MovieHashMap() {
        for (int i = 0; i < tableSize; i++) {
            HashNode* curr = buckets[i];
            while (curr != nullptr) {
                HashNode* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
        delete[] buckets;
    }

    // Insert or update movie -> O(1) average, O(N) worst
    void insertMovie(const Movie& m) {
        int idx = hashFunction(m.Movie_ID);
        HashNode* curr = buckets[idx];
        while (curr != nullptr) {
            if (curr->data.Movie_ID == m.Movie_ID) {
                curr->data = m;
                return;
            }
            curr = curr->next;
        }
        // Head insertion into chain -> O(1)
        HashNode* newNode = new HashNode(m);
        newNode->next = buckets[idx];
        buckets[idx] = newNode;
        itemCount++;
    }

    // Search by Movie_ID -> O(1) average, O(N) worst
    Movie* searchByID(int id) {
        int idx = hashFunction(id);
        HashNode* curr = buckets[idx];
        while (curr != nullptr) {
            if (curr->data.Movie_ID == id) {
                return &curr->data;
            }
            curr = curr->next;
        }
        return nullptr;
    }

    // Filter movies by genre -> O(N) scan across all bucket chains
    int filterByGenre(const std::string& genre, Movie* results, int maxResults) {
        int found = 0;
        for (int i = 0; i < tableSize; i++) {
            HashNode* curr = buckets[i];
            while (curr != nullptr) {
                if (curr->data.Genre == genre) {
                    if (results != nullptr && found < maxResults) {
                        results[found] = curr->data;
                    }
                    found++;
                }
                curr = curr->next;
            }
        }
        return found;
    }

    int size() const { return itemCount; }
};

#endif
