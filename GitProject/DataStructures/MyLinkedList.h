#pragma once
#include <string>
#include <stdexcept>

using namespace std;

namespace mygit {
    namespace datastructures {

        class MyLinkedList {
        private:
            struct Node {
                string commitId;
                Node* next;
                Node* prev;

                Node(const string& id) {
                    commitId = id;
                    next = nullptr;
                    prev = nullptr;
                }
            };

            Node* head;
            Node* tail;
            int currentSize;

        public:
            MyLinkedList() {
                head = nullptr;
                tail = nullptr;
                currentSize = 0;
            }

            ~MyLinkedList() {
                clear();
            }

            MyLinkedList(const MyLinkedList& other) {
                head = nullptr;
                tail = nullptr;
                currentSize = 0;

                Node* current = other.head;

                while (current != nullptr) {
                    pushBack(current->commitId);
                    current = current->next;
                }
            }

            MyLinkedList& operator=(const MyLinkedList& other) {
                if (this != &other) {
                    clear();

                    Node* current = other.head;

                    while (current != nullptr) {
                        pushBack(current->commitId);
                        current = current->next;
                    }
                }

                return *this;
            }

            void pushBack(const string& commitId) {
                Node* newNode = new Node(commitId);

                if (tail == nullptr) {
                    head = newNode;
                    tail = newNode;
                }
                else {
                    tail->next = newNode;
                    newNode->prev = tail;
                    tail = newNode;
                }

                currentSize++;
            }

            void pushFront(const string& commitId) {
                Node* newNode = new Node(commitId);

                if (head == nullptr) {
                    head = newNode;
                    tail = newNode;
                }
                else {
                    newNode->next = head;
                    head->prev = newNode;
                    head = newNode;
                }

                currentSize++;
            }

            void remove(const string& commitId) {
                Node* current = head;

                while (current != nullptr) {
                    if (current->commitId == commitId) {
                        if (current->prev != nullptr) {
                            current->prev->next = current->next;
                        }
                        else {
                            head = current->next;
                        }

                        if (current->next != nullptr) {
                            current->next->prev = current->prev;
                        }
                        else {
                            tail = current->prev;
                        }

                        delete current;
                        currentSize--;
                        return;
                    }

                    current = current->next;
                }
            }

            string& get(int index) {
                if (index < 0 || index >= currentSize) {
                    throw out_of_range("Invalid index");
                }

                Node* current;

                if (index < currentSize / 2) {
                    current = head;

                    for (int i = 0; i < index; i++) {
                        current = current->next;
                    }
                }
                else {
                    current = tail;

                    for (int i = currentSize - 1; i > index; i--) {
                        current = current->prev;
                    }
                }

                return current->commitId;
            }

            string& getFromTail(int index) {
                if (index < 0 || index >= currentSize) {
                    throw out_of_range("Invalid index");
                }

                Node* current = tail;

                for (int i = 0; i < index; i++) {
                    current = current->prev;
                }

                return current->commitId;
            }

            bool contains(const string& commitId) const {
                Node* current = head;

                while (current != nullptr) {
                    if (current->commitId == commitId) {
                        return true;
                    }

                    current = current->next;
                }

                return false;
            }

            string& front() {
                if (head == nullptr) {
                    throw out_of_range("List is empty");
                }

                return head->commitId;
            }

            string& back() {
                if (tail == nullptr) {
                    throw out_of_range("List is empty");
                }

                return tail->commitId;
            }

            int size() const {
                return currentSize;
            }

            bool isEmpty() const {
                return currentSize == 0;
            }

            void clear() {
                Node* current = head;

                while (current != nullptr) {
                    Node* nextNode = current->next;
                    delete current;
                    current = nextNode;
                }

                head = nullptr;
                tail = nullptr;
                currentSize = 0;
            }
        };

    }
}
