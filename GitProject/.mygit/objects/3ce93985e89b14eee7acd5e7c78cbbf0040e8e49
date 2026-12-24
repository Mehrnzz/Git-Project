
#include "RefTable.h"

namespace mygit {
    namespace core {

        RefTable::RefTable() {
            references.clear();
        }

        void RefTable::addReference(
            const string& branchName,
            const string& commitId
        ) {
            references[branchName] = commitId;
        }

        bool RefTable::updateReference(
            const string& branchName,
            const string& commitId
        ) {
            auto it = references.find(branchName);

            if (it == references.end()) {
                return false;
            }

            it->second = commitId;
            return true;
        }

        bool RefTable::removeReference(const string& branchName) {
            return references.erase(branchName) > 0;
        }

        bool RefTable::contains(const string& branchName) const {
            return references.find(branchName) != references.end();
        }

        string RefTable::getCommitId(const string& branchName) const {
            auto it = references.find(branchName);

            if (it == references.end()) {
                return "";
            }

            return it->second;
        }

        int RefTable::size() const {
            return static_cast<int>(references.size());
        }

        bool RefTable::isEmpty() const {
            return references.empty();
        }

        void RefTable::clear() {
            references.clear();
        }

    }
}
