//abdo men3em

#include "TrainAVLIndex.h"

#include <iostream>
#include <string>

using namespace std;

// Creates an empty AVL tree.
TrainAVLIndex::TrainAVLIndex() {
    root = nullptr;
    count = 0;
}

// Releases every tree node before the object is destroyed. (The trains themselves are NOT deleted.)
TrainAVLIndex::~TrainAVLIndex() {
    clear();
}

// Deletes a subtree using postorder traversal. Only the AVL nodes are deleted, never the Train.
void TrainAVLIndex::destroy(AVLNode* n) {
    if (n == nullptr) return;

    destroy(n->left);
    destroy(n->right);
    delete n;
}

// Returns the node height. An empty subtree has height 0.
int TrainAVLIndex::heightOf(AVLNode* n) {
    return (n == nullptr) ? 0 : n->height;
}

// Calculates the AVL balance factor: height(left) - height(right).
int TrainAVLIndex::balanceFactor(AVLNode* n) {
    return (n == nullptr)
        ? 0
        : heightOf(n->left) - heightOf(n->right);
}

// Recalculates a node's height using the heights of its children.
void TrainAVLIndex::updateHeight(AVLNode* n) {
    if (n == nullptr) return;

    int leftHeight = heightOf(n->left);
    int rightHeight = heightOf(n->right);
    n->height = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

// Finds the smallest key in a subtree by following left-child pointers.
static AVLNode* findMin(AVLNode* node) {
    AVLNode* current = node;
    while (current != nullptr && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

// LL case: single right rotation.
AVLNode* TrainAVLIndex::rotateLL(AVLNode* z) {
    AVLNode* newRoot = z->left;
    AVLNode* middleSubtree = newRoot->right;

    // Move the middle subtree while preserving the BST ordering.
    newRoot->right = z;
    z->left = middleSubtree;

    // Update the old root first; it is now below the new root.
    updateHeight(z);
    updateHeight(newRoot);
    return newRoot;
}

// RR case: single left rotation.
AVLNode* TrainAVLIndex::rotateRR(AVLNode* z) {
    AVLNode* newRoot = z->right;
    AVLNode* middleSubtree = newRoot->left;

    newRoot->left = z;
    z->right = middleSubtree;

    updateHeight(z);
    updateHeight(newRoot);
    return newRoot;
}

// LR case: left-rotate the left child, then right-rotate the node.
AVLNode* TrainAVLIndex::rotateLR(AVLNode* z) {
    z->left = rotateRR(z->left);
    return rotateLL(z);
}

// RL case: right-rotate the right child, then left-rotate the node.
AVLNode* TrainAVLIndex::rotateRL(AVLNode* z) {
    z->right = rotateLL(z->right);
    return rotateRR(z);
}

// Updates the height of a node and fixes it with the right rotation if it became unbalanced.
// Used on the way back from both insert and remove.
AVLNode* TrainAVLIndex::rebalance(AVLNode* n) {
    updateHeight(n);
    int balance = balanceFactor(n);

    if (balance > 1) {
        if (balanceFactor(n->left) >= 0) {
            cout << "  [AVL] LL rotation at train " << n->key << endl;
            return rotateLL(n);
        }
        cout << "  [AVL] LR rotation at train " << n->key << endl;
        return rotateLR(n);
    }
    if (balance < -1) {
        if (balanceFactor(n->right) <= 0) {
            cout << "  [AVL] RR rotation at train " << n->key << endl;
            return rotateRR(n);
        }
        cout << "  [AVL] RL rotation at train " << n->key << endl;
        return rotateRL(n);
    }
    return n;
}

// Inserts recursively by train number and restores AVL balance on the way back.
// 'ok' tells whether a new node was actually created.
AVLNode* TrainAVLIndex::insertNode(AVLNode* n, int key, Train* train, bool& ok) {
    if (n == nullptr) {
        ok = true;
        ++count;
        return new AVLNode{key, train, nullptr, nullptr, 1};
    }

    if (key < n->key) {
        n->left = insertNode(n->left, key, train, ok);
    } else if (key > n->key) {
        n->right = insertNode(n->right, key, train, ok);
    } else {
        // the train number is the unique key, so duplicates are not inserted
        ok = false;
        return n;
    }

    return rebalance(n);
}

// Removes a key recursively. The returned pointer is the possibly new subtree root.
// Rebalancing is performed while the recursion unwinds toward the root.
AVLNode* TrainAVLIndex::removeNode(AVLNode* n, int key, bool& ok) {
    if (n == nullptr) {
        ok = false;
        return nullptr;
    }

    if (key < n->key) {
        n->left = removeNode(n->left, key, ok);
    } else if (key > n->key) {
        n->right = removeNode(n->right, key, ok);
    } else {
        ok = true;

        // Zero or one child: delete this node and return its existing child (if any).
        // Only the AVL node is deleted. The Train belongs to the schedule list.
        if (n->left == nullptr || n->right == nullptr) {
            AVLNode* child = (n->left != nullptr) ? n->left : n->right;
            delete n;
            --count;
            return child;
        }

        // Two children: copy the inorder successor's key and train pointer, then delete the successor node.
        AVLNode* successor = findMin(n->right);
        n->key = successor->key;
        n->train = successor->train;

        // Keep a separate flag because 'ok' refers to the original requested key.
        bool successorRemoved = false;
        n->right = removeNode(n->right, successor->key, successorRemoved);
    }

    return rebalance(n);
}

// Public insertion interface. The root may change after a rotation.
bool TrainAVLIndex::insert(int number, Train* train) {
    bool inserted = false;
    root = insertNode(root, number, train, inserted);
    return inserted;
}

// Public deletion interface. The root may change after deletion or rotation.
bool TrainAVLIndex::remove(int number) {
    bool removed = false;
    root = removeNode(root, number, removed);
    return removed;
}

// Iterative search using the BST ordering property. Returns the Train* or nullptr.
Train* TrainAVLIndex::search(int number) {
    AVLNode* current = root;
    while (current != nullptr) {
        if (number == current->key) return current->train;
        current = (number < current->key) ? current->left : current->right;
    }
    return nullptr;
}

// Inorder traversal prints the trains in ascending train-number order.
static void inorderPrint(const AVLNode* node) {
    if (node == nullptr) return;

    inorderPrint(node->left);
    if (node->train != nullptr) {
        cout << "  #" << node->key << " | " << node->train->name << " | "
             << node->train->source << " -> " << node->train->destination << endl;
    } else {
        cout << "  #" << node->key << endl;
    }
    inorderPrint(node->right);
}

// Displays all trains in ascending order of train number.
void TrainAVLIndex::displayInorder() const {
    if (root == nullptr) {
        cout << "  (no trains in the index)" << endl;
        return;
    }
    inorderPrint(root);
}

// Height of the complete AVL tree.
int TrainAVLIndex::height() const {
    return heightOf(root);
}

// Number of trains stored in the tree.
int TrainAVLIndex::size() const {
    return count;
}

// Removes every tree node (the trains stay alive: the schedule list owns them).
void TrainAVLIndex::clear() {
    destroy(root);
    root = nullptr;
    count = 0;
}
