
#pragma once

#include <string>
#include <stdexcept>
#include "MyLinkedList.h"

using namespace std;

namespace mygit {
    namespace datastructures {

        class BranchTree {
        private:
            struct BranchNode {
                string name;
                string parentName;
                string forkCommitId;
                MyLinkedList commits;
                BranchNode* firstChild;
                BranchNode* nextSibling;

                BranchNode(const string& branchName,
                    const string& parent,
                    const string& forkId) {
                    name = branchName;
                    parentName = parent;
                    forkCommitId = forkId;
                    firstChild = nullptr;
                    nextSibling = nullptr;
                }
            };

            BranchNode* root;
            int branchCount;

            BranchNode* findNode(const string& name) const {
                if (root == nullptr) {
                    return nullptr;
                }

                BranchNode* current = root;

                while (current != nullptr) {
                    if (current->name == name) {
                        return current;
                    }

                    BranchNode* result = findInChildren(current->firstChild, name);

                    if (result != nullptr) {
                        return result;
                    }

                    current = current->nextSibling;
                }

                return nullptr;
            }

            BranchNode* findInChildren(BranchNode* node,
                const string& name) const {
                while (node != nullptr) {
                    if (node->name == name) {
                        return node;
                    }

                    BranchNode* result = findInChildren(node->firstChild, name);

                    if (result != nullptr) {
                        return result;
                    }

                    node = node->nextSibling;
                }

                return nullptr;
            }

            void deleteTree(BranchNode* node) {
                if (node == nullptr) {
                    return;
                }

                deleteTree(node->firstChild);
                deleteTree(node->nextSibling);
                delete node;
            }

        public:
            BranchTree() {
                root = nullptr;
                branchCount = 0;
            }

            ~BranchTree() {
                deleteTree(root);
            }

            BranchTree(const BranchTree&) = delete;
            BranchTree& operator=(const BranchTree&) = delete;

            bool addRoot(const string& name) {
                if (root != nullptr || name.empty()) {
                    return false;
                }

                root = new BranchNode(name, "", "");
                branchCount++;
                return true;
            }

            bool addBranch(const string& name,
                const string& parentName,
                const string& forkCommitId) {
                if (name.empty() || findNode(name) != nullptr) {
                    return false;
                }

                BranchNode* parent = findNode(parentName);

                if (parent == nullptr) {
                    return false;
                }

                BranchNode* newBranch =
                    new BranchNode(name, parentName, forkCommitId);

                newBranch->nextSibling = parent->firstChild;
                parent->firstChild = newBranch;

                branchCount++;
                return true;
            }

            bool contains(const string& name) const {
                return findNode(name) != nullptr;
            }

            bool addCommit(const string& branchName,
                const string& commitId) {
                BranchNode* branch = findNode(branchName);

                if (branch == nullptr) {
                    return false;
                }

                branch->commits.pushBack(commitId);
                return true;
            }

            MyLinkedList* getCommits(const string& branchName) {
                BranchNode* branch = findNode(branchName);

                if (branch == nullptr) {
                    return nullptr;
                }

                return &branch->commits;
            }

            string getParent(const string& branchName) const {
                BranchNode* branch = findNode(branchName);

                if (branch == nullptr) {
                    throw out_of_range("Branch not found");
                }

                return branch->parentName;
            }

            string getForkCommitId(const string& branchName) const {
                BranchNode* branch = findNode(branchName);

                if (branch == nullptr) {
                    throw out_of_range("Branch not found");
                }

                return branch->forkCommitId;
            }

            int size() const {
                return branchCount;
            }

            bool isEmpty() const {
                return root == nullptr;
            }

            void clear() {
                deleteTree(root);
                root = nullptr;
                branchCount = 0;
            }
        };

    }
}

#pragma once

#include <string>
#include <stdexcept>
#include "MyLinkedList.h"

using namespace std;

namespace mygit {
    namespace datastructures {

        class BranchTree {
        private:
            struct BranchNode {
                string name;
                string parentName;
                string forkCommitId;
                MyLinkedList commits;
                BranchNode* firstChild;
                BranchNode* nextSibling;

                BranchNode(const string& branchName,
                    const string& parent,
                    const string& forkId) {
                    name = branchName;
                    parentName = parent;
                    forkCommitId = forkId;
                    firstChild = nullptr;
                    nextSibling = nullptr;
                }
            };

            BranchNode* root;
            int branchCount;

            BranchNode* findNode(const string& name) const {
                if (root == nullptr) {
                    return nullptr;
                }

                BranchNode* current = root;

                while (current != nullptr) {
                    if (current->name == name) {
                        return current;
                    }

                    BranchNode* result = findInChildren(current->firstChild, name);

                    if (result != nullptr) {
                        return result;
                    }

                    current = current->nextSibling;
                }

                return nullptr;
            }

            BranchNode* findInChildren(BranchNode* node,
                const string& name) const {
                while (node != nullptr) {
                    if (node->name == name) {
                        return node;
                    }

                    BranchNode* result = findInChildren(node->firstChild, name);

                    if (result != nullptr) {
                        return result;
                    }

                    node = node->nextSibling;
                }

                return nullptr;
            }

            void deleteTree(BranchNode* node) {
                if (node == nullptr) {
                    return;
                }

                deleteTree(node->firstChild);
                deleteTree(node->nextSibling);
                delete node;
            }

        public:
            BranchTree() {
                root = nullptr;
                branchCount = 0;
            }

            ~BranchTree() {
                deleteTree(root);
            }

            BranchTree(const BranchTree&) = delete;
            BranchTree& operator=(const BranchTree&) = delete;

            bool addRoot(const string& name) {
                if (root != nullptr || name.empty()) {
                    return false;
                }

                root = new BranchNode(name, "", "");
                branchCount++;
                return true;
            }

            bool addBranch(const string& name,
                const string& parentName,
                const string& forkCommitId) {
                if (name.empty() || findNode(name) != nullptr) {
                    return false;
                }

                BranchNode* parent = findNode(parentName);

                if (parent == nullptr) {
                    return false;
                }

                BranchNode* newBranch =
                    new BranchNode(name, parentName, forkCommitId);

                newBranch->nextSibling = parent->firstChild;
                parent->firstChild = newBranch;

                branchCount++;
                return true;
            }

            bool contains(const string& name) const {
                return findNode(name) != nullptr;
            }

            bool addCommit(const string& branchName,
                const string& commitId) {
                BranchNode* branch = findNode(branchName);

                if (branch == nullptr) {
                    return false;
                }

                branch->commits.pushBack(commitId);
                return true;
            }

            MyLinkedList* getCommits(const string& branchName) {
                BranchNode* branch = findNode(branchName);

                if (branch == nullptr) {
                    return nullptr;
                }

                return &branch->commits;
            }

            string getParent(const string& branchName) const {
                BranchNode* branch = findNode(branchName);

                if (branch == nullptr) {
                    throw out_of_range("Branch not found");
                }

                return branch->parentName;
            }

            string getForkCommitId(const string& branchName) const {
                BranchNode* branch = findNode(branchName);

                if (branch == nullptr) {
                    throw out_of_range("Branch not found");
                }

                return branch->forkCommitId;
            }

            int size() const {
                return branchCount;
            }

            bool isEmpty() const {
                return root == nullptr;
            }

            void clear() {
                deleteTree(root);
                root = nullptr;
                branchCount = 0;
            }
        };

    }
}
