#pragma once
// ===== Module 4 : AVL Tree indexing trains by number (stores Train*, does NOT own them) =====
#include "common.h"

struct AVLNode {
    int key;               // train number
    Train* train;          // points to a node of TrainScheduleList
    AVLNode* left;
    AVLNode* right;
    int height;
};

class TrainAVLIndex {
    AVLNode* root;
    int count;

    // private helpers (names are part of the contract)
    static int heightOf(AVLNode* n);
    static int balanceFactor(AVLNode* n);
    static void updateHeight(AVLNode* n);
    AVLNode* rotateLL(AVLNode* z);   // single right rotation
    AVLNode* rotateRR(AVLNode* z);   // single left rotation
    AVLNode* rotateLR(AVLNode* z);   // left rotate z->left, then rotateLL(z)
    AVLNode* rotateRL(AVLNode* z);   // right rotate z->right, then rotateRR(z)
    AVLNode* rebalance(AVLNode* n);
    AVLNode* insertNode(AVLNode* n, int key, Train* train, bool& ok);
    AVLNode* removeNode(AVLNode* n, int key, bool& ok);
    void destroy(AVLNode* n);
public:
    TrainAVLIndex();
    ~TrainAVLIndex();
    TrainAVLIndex(const TrainAVLIndex&) = delete;
    TrainAVLIndex& operator=(const TrainAVLIndex&) = delete;

    bool insert(int number, Train* train);
    bool remove(int number);
    Train* search(int number);
    void displayInorder() const;
    int height() const;
    int size() const;
    void clear();
};
