
#pragma once

#include <string>
#include <algorithm>

using namespace std;

namespace mygit {
    namespace datastructures {

        template <typename T>
        class AVLTree {
        private:
            struct Node {
                string key;
                T value;
                Node* left;
                Node* right;
                int height;

                Node(const string& k, const T& v) {
                    key = k;
                    value = v;
                    left = nullptr;
                    right = nullptr;
                    height = 1;
                }
            };

            Node* root;
            int currentSize;

            int getHeight(Node* node) const {
                return node == nullptr ? 0 : node->height;
            }

            int getBalance(Node* node) const {
                return node == nullptr ? 0 :
                    getHeight(node->left) - getHeight(node->right);
            }

            void updateHeight(Node* node) {
                node->height = 1 + max(
                    getHeight(node->left),
                    getHeight(node->right)
                );
            }

            Node* rotateRight(Node* y) {
                Node* x = y->left;
                Node* temp = x->right;

                x->right = y;
                y->left = temp;

                updateHeight(y);
                updateHeight(x);

                return x;
            }

            Node* rotateLeft(Node* x) {
                Node* y = x->right;
                Node* temp = y->left;

                y->left = x;
                x->right = temp;

                updateHeight(x);
                updateHeight(y);

                return y;
            }

            Node* balanceNode(Node* node) {
                if (node == nullptr) {
                    return nullptr;
                }

                updateHeight(node);

                int balance = getBalance(node);

                if (balance > 1) {
                    if (getBalance(node->left) < 0) {
                        node->left = rotateLeft(node->left);
                    }

                    return rotateRight(node);
                }

                if (balance < -1) {
                    if (getBalance(node->right) > 0) {
                        node->right = rotateRight(node->right);
                    }

                    return rotateLeft(node);
                }

                return node;
            }

            Node* insertNode(Node* node, const string& key, const T& value) {
                if (node == nullptr) {
                    currentSize++;
                    return new Node(key, value);
                }

                if (key < node->key) {
                    node->left = insertNode(node->left, key, value);
                }
                else if (key > node->key) {
                    node->right = insertNode(node->right, key, value);
                }
                else {
                    node->value = value;
                    return node;
                }

                return balanceNode(node);
            }

            Node* findNode(Node* node, const string& key) const {
                while (node != nullptr) {
                    if (key == node->key) {
                        return node;
                    }

                    if (key < node->key) {
                        node = node->left;
                    }
                    else {
                        node = node->right;
                    }
                }

                return nullptr;
            }

            Node* minimum(Node* node) const {
                while (node->left != nullptr) {
                    node = node->left;
                }

                return node;
            }

            Node* removeNode(Node* node, const string& key) {
                if (node == nullptr) {
                    return nullptr;
                }

                if (key < node->key) {
                    node->left = removeNode(node->left, key);
                }
                else if (key > node->key) {
                    node->right = removeNode(node->right, key);
                }
                else {
                    if (node->left == nullptr || node->right == nullptr) {
                        Node* child = node->left != nullptr
                            ? node->left : node->right;

                        delete node;
                        currentSize--;

                        return child;
                    }

                    Node* successor = minimum(node->right);

                    node->key = successor->key;
                    node->value = successor->value;

                    node->right = removeNode(node->right, successor->key);
                }

                return balanceNode(node);
            }

            void clearNode(Node* node) {
                if (node == nullptr) {
                    return;
                }

                clearNode(node->left);
                clearNode(node->right);
                delete node;
            }

            template <typename Function>
            void traverseNode(Node* node, Function& function) const {
                if (node == nullptr) {
                    return;
                }

                traverseNode(node->left, function);
                function(node->key, node->value);
                traverseNode(node->right, function);
            }

        public:
            AVLTree() {
                root = nullptr;
                currentSize = 0;
            }

            ~AVLTree() {
                clear();
            }

            AVLTree(const AVLTree&) = delete;
            AVLTree& operator=(const AVLTree&) = delete;

            void insert(const string& key, const T& value) {
                root = insertNode(root, key, value);
            }

            T* find(const string& key) {
                Node* node = findNode(root, key);
                return node == nullptr ? nullptr : &node->value;
            }

            const T* find(const string& key) const {
                Node* node = findNode(root, key);
                return node == nullptr ? nullptr : &node->value;
            }

            bool contains(const string& key) const {
                return findNode(root, key) != nullptr;
            }

            bool remove(const string& key) {
                if (!contains(key)) {
                    return false;
                }

                root = removeNode(root, key);
                return true;
            }

            template <typename Function>
            void inOrder(Function function) const {
                traverseNode(root, function);
            }

            int size() const {
                return currentSize;
            }

            bool isEmpty() const {
                return currentSize == 0;
            }

            void clear() {
                clearNode(root);
                root = nullptr;
                currentSize = 0;
            }
        };

    }
}
