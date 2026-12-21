
#include "MergeState.h"

namespace mygit {
    namespace core {

        MergeState::MergeState() {
            sourceBranch = "";
            targetBranch = "";
            active = false;
        }

        void MergeState::startMerge(const string& source, const string& target) {
            sourceBranch = source;
            targetBranch = target;
            conflicts.clear();
            active = true;
        }

        void MergeState::addConflict(const Conflict& conflict) {
            conflicts.push_back(conflict);
        }

        void MergeState::clear() {
            sourceBranch = "";
            targetBranch = "";
            conflicts.clear();
            active = false;
        }

        string MergeState::getSourceBranch() const {
            return sourceBranch;
        }

        string MergeState::getTargetBranch() const {
            return targetBranch;
        }

        const vector<Conflict>& MergeState::getConflicts() const {
            return conflicts;
        }

        bool MergeState::isActive() const {
            return active;
        }

        bool MergeState::hasConflicts() const {
            return !conflicts.empty();
        }

        bool MergeState::isResolved() const {
            if (!active) {
                return false;
            }

            for (const Conflict& conflict : conflicts) {
                if (!conflict.isResolved()) {
                    return false;
                }
            }

            return true;
        }

        void MergeState::setActive(bool status) {
            active = status;
        }

    }
}
