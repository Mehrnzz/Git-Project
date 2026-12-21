#pragma once


#include <string>
#include <stdexcept>

using namespace std;

namespace mygit {
    namespace datastructures {

        template <typename V>
        class MyHashMap {
        private:
            struct Node {
                string key;
                V value;
                Node* next;

                Node(const string& k, const V& v) {
                    key = k;
                    value = v;
                    next = nullptr;
                }
            };

            Node** buckets;
            int bucketCount;
            int currentSize;

            int hashFunction(const string& key) const {
                unsigned long hash = 5381;

                for (char ch : key) {
                    hash = hash * 33 + static_cast<unsigned char>(ch);
                }

                return static_cast<int>(hash % bucketCount);
            }

            void rehash() {
                int oldBucketCount = bucketCount;
                Node** oldBuckets = buckets;

                bucketCount *= 2;
                buckets = new Node * [bucketCount];

                for (int i = 0; i < bucketCount; i++) {
                    buckets[i] = nullptr;
                }

                for (int i = 0; i < oldBucketCount; i++) {
                    Node* current = oldBuckets[i];

                    while (current != nullptr) {
                        Node* nextNode = current->next;
                        int index = hashFunction(current->key);

                        current->next = buckets[index];
                        buckets[index] = current;

                        current = nextNode;
                    }
                }

                delete[] oldBuckets;
            }

        public:
            MyHashMap(int capacity = 16) {
                if (capacity <= 0) {
                    throw invalid_argument("Capacity must be positive");
                }

                bucketCount = capacity;
                currentSize = 0;
                buckets = new Node * [bucketCount];

                for (int i = 0; i < bucketCount; i++) {
                    buckets[i] = nullptr;
                }
            }

            ~MyHashMap() {
                clear();
                delete[] buckets;
            }

            MyHashMap(const MyHashMap&) = delete;
            MyHashMap& operator=(const MyHashMap&) = delete;

            void put(const string& key, const V& value) {
                int index = hashFunction(key);
                Node* current = buckets[index];

                while (current != nullptr) {
                    if (current->key == key) {
                        current->value = value;
                        return;
                    }

                    current = current->next;
                }

                if (currentSize + 1 > bucketCount * 0.75) {
                    rehash();
                    index = hashFunction(key);
                }

                Node* newNode = new Node(key, value);
                newNode->next = buckets[index];
                buckets[index] = newNode;

                currentSize++;
            }

            V& get(const string& key) {
                int index = hashFunction(key);
                Node* current = buckets[index];

                while (current != nullptr) {
                    if (current->key == key) {
                        return current->value;
                    }

                    current = current->next;
                }

                throw out_of_range("Key not found");
            }

            bool contains(const string& key) const {
                int index = hashFunction(key);
                Node* current = buckets[index];

                while (current != nullptr) {
                    if (current->key == key) {
                        return true;
                    }

                    current = current->next;
                }

                return false;
            }

            bool remove(const string& key) {
                int index = hashFunction(key);
                Node* current = buckets[index];
                Node* previous = nullptr;

                while (current != nullptr) {
                    if (current->key == key) {
                        if (previous == nullptr) {
                            buckets[index] = current->next;
                        }
                        else {
                            previous->next = current->next;
                        }

                        delete current;
                        currentSize--;
                        return true;
                    }

                    previous = current;
                    current = current->next;
                }

                return false;
            }

            int size() const {
                return currentSize;
            }

            bool isEmpty() const {
                return currentSize == 0;
            }

            void clear() {
                for (int i = 0; i < bucketCount; i++) {
                    Node* current = buckets[i];

                    while (current != nullptr) {
                        Node* nextNode = current->next;
                        delete current;
                        current = nextNode;
                    }

                    buckets[i] = nullptr;
                }

                currentSize = 0;
            }
        };

    }
}
