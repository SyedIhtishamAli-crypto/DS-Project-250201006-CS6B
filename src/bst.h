#ifndef BST_H
#define BST_H

#include "movie.h"

// Node structure for DS2 (Binary Search Tree)
struct BSTNode {
    Movie data;
    BSTNode* left;
    BSTNode* right;

    BSTNode(const Movie& m) : data(m), left(nullptr), right(nullptr) {}
};

// DS2 (Intermediate): Custom Binary Search Tree keyed by Movie_ID
class MovieBST {
private:
    BSTNode* root;
    int nodeCount;

    // Iterative insertion prevents stack overflow on large sequential datasets
    void insertNode(const Movie& m) {
        BSTNode* newNode = new BSTNode(m);
        if (root == nullptr) {
            root = newNode;
            nodeCount++;
            return;
        }

        BSTNode* curr = root;
        BSTNode* parent = nullptr;
        while (curr != nullptr) {
            parent = curr;
            if (m.Movie_ID < curr->data.Movie_ID) {
                curr = curr->left;
            } else if (m.Movie_ID > curr->data.Movie_ID) {
                curr = curr->right;
            } else {
                // Duplicate Movie_ID: update existing record
                curr->data = m;
                delete newNode;
                return;
            }
        }

        if (m.Movie_ID < parent->data.Movie_ID) {
            parent->left = newNode;
        } else {
            parent->right = newNode;
        }
        nodeCount++;
    }

    // Iterative traversal to filter by genre -> O(N)
    void filterHelper(BSTNode* node, const std::string& genre, Movie* results, int maxResults, int& found) {
        if (node == nullptr) return;
        filterHelper(node->left, genre, results, maxResults, found);
        if (node->data.Genre == genre) {
            if (results != nullptr && found < maxResults) {
                results[found] = node->data;
            }
            found++;
        }
        filterHelper(node->right, genre, results, maxResults, found);
    }

    // Post-order cleanup to prevent memory leaks
    void destroyTree(BSTNode* node) {
        if (node == nullptr) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    MovieBST() : root(nullptr), nodeCount(0) {}

    ~MovieBST() {
        destroyTree(root);
    }

    // Insert movie keyed by Movie_ID -> O(log N) average, O(N) worst
    void insertMovie(const Movie& m) {
        insertNode(m);
    }

    // Search by Movie_ID -> O(log N) average, O(N) worst
    Movie* searchByID(int id) {
        BSTNode* curr = root;
        while (curr != nullptr) {
            if (id == curr->data.Movie_ID) {
                return &curr->data;
            } else if (id < curr->data.Movie_ID) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }
        return nullptr;
    }

    // Filter movies by genre -> O(N) full tree traversal
    int filterByGenre(const std::string& genre, Movie* results, int maxResults) {
        int found = 0;
        filterHelper(root, genre, results, maxResults, found);
        return found;
    }

    int size() const { return nodeCount; }
};

#endif
