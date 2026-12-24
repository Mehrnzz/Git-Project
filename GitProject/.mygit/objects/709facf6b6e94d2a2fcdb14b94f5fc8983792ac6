#pragma once


#include <stdexcept>

using namespace std;

namespace mygit {
    namespace datastructures {

        template <typename T>
        class MyArrayList {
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

        public:
            MyArrayList() {
                currentCapacity = 4;
                currentSize = 0;
                data = new T[currentCapacity];
            }

            ~MyArrayList() {
                delete[] data;
            }

            MyArrayList(const MyArrayList& other) {
                currentCapacity = other.currentCapacity;
                currentSize = other.currentSize;
                data = new T[currentCapacity];

                for (int i = 0; i < currentSize; i++) {
                    data[i] = other.data[i];
                }
            }

            MyArrayList& operator=(const MyArrayList& other) {
                if (this != &other) {
                    T* newData = new T[other.currentCapacity];

                    for (int i = 0; i < other.currentSize; i++) {
                        newData[i] = other.data[i];
                    }

                    delete[] data;
                    data = newData;
                    currentSize = other.currentSize;
                    currentCapacity = other.currentCapacity;
                }

                return *this;
            }

            void add(const T& value) {
                if (currentSize == currentCapacity) {
                    resize(currentCapacity * 2);
                }

                data[currentSize] = value;
                currentSize++;
            }

            void insert(int index, const T& value) {
                if (index < 0 || index > currentSize) {
                    throw out_of_range("Invalid index");
                }

                if (currentSize == currentCapacity) {
                    resize(currentCapacity * 2);
                }

                for (int i = currentSize; i > index; i--) {
                    data[i] = data[i - 1];
                }

                data[index] = value;
                currentSize++;
            }

            void removeAt(int index) {
                if (index < 0 || index >= currentSize) {
                    throw out_of_range("Invalid index");
                }

                for (int i = index; i < currentSize - 1; i++) {
                    data[i] = data[i + 1];
                }

                currentSize--;
            }

            T& get(int index) {
                if (index < 0 || index >= currentSize) {
                    throw out_of_range("Invalid index");
                }

                return data[index];
            }

            void set(int index, const T& value) {
                if (index < 0 || index >= currentSize) {
                    throw out_of_range("Invalid index");
                }

                data[index] = value;
            }

            int size() const {
                return currentSize;
            }

            int capacity() const {
                return currentCapacity;
            }

            bool isEmpty() const {
                return currentSize == 0;
            }

            void clear() {
                currentSize = 0;
            }

            T& operator[](int index) {
                return get(index);
            }

            const T& operator[](int index) const {
                if (index < 0 || index >= currentSize) {
                    throw out_of_range("Invalid index");
                }

                return data[index];
            }
        };

    }
}
