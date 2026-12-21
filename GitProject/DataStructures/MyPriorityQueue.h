
#pragma once

#include <stdexcept>

using namespace std;

namespace mygit {
    namespace datastructures {

        template <typename T>
        class MyPriorityQueue {
        private:
            T* data;
            int currentSize;
            int currentCapacity;

            void resize(int newCapacity) {
                T* newData = new T[newCapacity];

                for (int i = 0; i < currentSize; i++) {
                    newData[i] = data[i];
                }

                delete[] data;
                data = newData;
                currentCapacity = newCapacity;
            }

            void siftUp(int index) {
                while (index > 0) {
                    int parent = (index - 1) / 2;

                    if (!(data[index] < data[parent])) {
                        break;
                    }

                    T temp = data[index];
                    data[index] = data[parent];
                    data[parent] = temp;

                    index = parent;
                }
            }

            void siftDown(int index) {
                while (true) {
                    int left = 2 * index + 1;
                    int right = 2 * index + 2;
                    int smallest = index;

                    if (left < currentSize && data[left] < data[smallest]) {
                        smallest = left;
                    }

                    if (right < currentSize && data[right] < data[smallest]) {
                        smallest = right;
                    }

                    if (smallest == index) {
                        break;
                    }

                    T temp = data[index];
                    data[index] = data[smallest];
                    data[smallest] = temp;

                    index = smallest;
                }
            }

        public:
            MyPriorityQueue() {
                currentCapacity = 8;
                currentSize = 0;
                data = new T[currentCapacity];
            }

            ~MyPriorityQueue() {
                delete[] data;
            }

            MyPriorityQueue(const MyPriorityQueue&) = delete;
            MyPriorityQueue& operator=(const MyPriorityQueue&) = delete;

            void push(const T& value) {
                if (currentSize == currentCapacity) {
                    resize(currentCapacity * 2);
                }

                data[currentSize] = value;
                siftUp(currentSize);
                currentSize++;
            }

            const T& top() const {
                if (isEmpty()) {
                    throw out_of_range("Priority queue is empty");
                }

                return data[0];
            }

            void pop() {
                if (isEmpty()) {
                    throw out_of_range("Priority queue is empty");
                }

                data[0] = data[currentSize - 1];
                currentSize--;

                if (currentSize > 0) {
                    siftDown(0);
                }
            }

            int size() const {
                return currentSize;
            }

            bool isEmpty() const {
                return currentSize == 0;
            }

            void clear() {
                currentSize = 0;
            }
        };

    }
}
