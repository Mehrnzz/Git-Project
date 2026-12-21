
#pragma once

#include <string>

using namespace std;

namespace mygit {
    namespace core {

        class PullRequest {
        public:
            enum Status {
                OPEN,
                REJECTED,
                MERGED
            };

        private:
            int id;
            string title;
            string sourceBranch;
            string targetBranch;
            Status status;

        public:
            PullRequest();

            PullRequest(
                int id,
                const string& title,
                const string& sourceBranch,
                const string& targetBranch
            );

            int getId() const;
            string getTitle() const;
            string getSourceBranch() const;
            string getTargetBranch() const;
            Status getStatus() const;

            void setTitle(const string& title);

            void reject();
            void merge();

            bool isOpen() const;
        };

    }
}
