
#pragma once

#include <string>
#include <unordered_map>

using namespace std;

namespace mygit {
    namespace core {

        class RefTable {
        private:
            unordered_map<string, string> references;

        public:
            RefTable();

            void addReference(
                const string& branchName,
                const string& commitId
            );

            bool updateReference(
                const string& branchName,
                const string& commitId
            );

            bool removeReference(const string& branchName);

            bool contains(const string& branchName) const;

            string getCommitId(const string& branchName) const;

            int size() const;

            bool isEmpty() const;

            void clear();
        };

    }
}
