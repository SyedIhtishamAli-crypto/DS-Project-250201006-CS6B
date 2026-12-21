#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include "movie.h"

// DS1 (Baseline): Custom resizable dynamic array using raw pointers
class DynamicArray {
private:
    Movie* data;
    int capacity;
    int count;

    // Doubles array capacity when full -> O(1) amortized insertion
    void resize() {
        capacity *= 2;
        Movie* newData = new Movie[capacity];
        for (int i = 0; i < count; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }

public:
    DynamicArray(int initialCap = 100) : capacity(initialCap), count(0) {
        data = new Movie[capacity];
    }

    ~DynamicArray() {
        delete[] data;
    }

    // Insert movie at the end -> O(1) amortized
    void insertMovie(const Movie& m) {
        if (count == capacity) {
            resize();
        }
        data[count++] = m;
    }

    // Sequential linear scan by Movie_ID -> O(N)
    Movie* searchByID(int id) {
        for (int i = 0; i < count; i++) {
            if (data[i].Movie_ID == id) {
                return &data[i];
            }
        }
        return nullptr;
    }

    // Filter movies by genre -> O(N) contiguous cache-friendly scan
    int filterByGenre(const std::string& genre, Movie* results, int maxResults) {
        int found = 0;
        for (int i = 0; i < count; i++) {
            if (data[i].Genre == genre) {
                if (results != nullptr && found < maxResults) {
                    results[found] = data[i];
                }
                found++;
            }
        }
        return found;
    }

    int size() const { return count; }
};

#endif
