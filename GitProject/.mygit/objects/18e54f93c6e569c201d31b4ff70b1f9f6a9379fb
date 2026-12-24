
#include "Branch.h"

namespace mygit {
    namespace core {

        Branch::Branch() {
            name = "";
            headCommitId = "";
        }

        Branch::Branch(
            const string& name,
            const string& headCommitId
        ) {
            this->name = name;
            this->headCommitId = headCommitId;
        }

        string Branch::getName() const {
            return name;
        }

        string Branch::getHeadCommitId() const {
            return headCommitId;
        }

        void Branch::setName(const string& name) {
            this->name = name;
        }

        void Branch::setHeadCommitId(const string& headCommitId) {
            this->headCommitId = headCommitId;
        }

        bool Branch::isEmpty() const {
            return headCommitId.empty();
        }

    }
}
