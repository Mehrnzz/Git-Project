
#pragma once

#include <string>
#include <stdexcept>

using namespace std;

namespace mygit {
    namespace datastructures {

        template <typename T>
        class BST {
        private:
            struct Node {
                string key;
                T value;
                Node* left;
                Node* right;

                Node(const string& k, const T& v)
                    : key(k), value(v), left(nullptr), right(nullptr) {
                }
            };

            Node* root;
            int currentSize;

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
                }

                return node;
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
                while (node != nullptr && node->left != nullptr) {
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
                    if (node->left == nullptr) {
                        Node* temp = node->right;
                        delete node;
                        currentSize--;
                        return temp;
                    }

                    if (node->right == nullptr) {
                        Node* temp = node->left;
                        delete node;
                        currentSize--;
                        return temp;
                    }

                    Node* successor = minimum(node->right);
                    node->key = successor->key;
                    node->value = successor->value;
                    node->right = removeNode(node->right, successor->key);
                }

                return node;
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
            BST() {
                root = nullptr;
                currentSize = 0;
            }

            ~BST() {
                clear();
            }

            BST(const BST&) = delete;
            BST& operator=(const BST&) = delete;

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
