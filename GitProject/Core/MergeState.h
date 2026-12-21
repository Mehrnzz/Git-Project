
#pragma once

#include <string>
#include <vector>
#include "Conflict.h"

using namespace std;

namespace mygit {
    namespace core {

        class MergeState {
        private:
            string sourceBranch;
            string targetBranch;
            vector<Conflict> conflicts;
            bool active;

        public:
            MergeState();

            void startMerge(const string& source, const string& target);
            void addConflict(const Conflict& conflict);
            void clear();

            string getSourceBranch() const;
            string getTargetBranch() const;

            const vector<Conflict>& getConflicts() const;

            bool isActive() const;
            bool hasConflicts() const;
            bool isResolved() const;

            void setActive(bool status);
        };

    }
}
