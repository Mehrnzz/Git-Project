
#include "PullRequest.h"

namespace mygit {
    namespace core {

        PullRequest::PullRequest() {
            id = 0;
            title = "";
            sourceBranch = "";
            targetBranch = "";
            status = OPEN;
        }

        PullRequest::PullRequest(
            int id,
            const string& title,
            const string& sourceBranch,
            const string& targetBranch
        ) {
            this->id = id;
            this->title = title;
            this->sourceBranch = sourceBranch;
            this->targetBranch = targetBranch;
            status = OPEN;
        }

        int PullRequest::getId() const {
            return id;
        }

        string PullRequest::getTitle() const {
            return title;
        }

        string PullRequest::getSourceBranch() const {
            return sourceBranch;
        }

        string PullRequest::getTargetBranch() const {
            return targetBranch;
        }

        PullRequest::Status PullRequest::getStatus() const {
            return status;
        }

        void PullRequest::setTitle(const string& title) {
            this->title = title;
        }

        void PullRequest::reject() {
            if (status == OPEN) {
                status = REJECTED;
            }
        }

        void PullRequest::merge() {
            if (status == OPEN) {
                status = MERGED;
            }
        }

        bool PullRequest::isOpen() const {
            return status == OPEN;
        }

    }
}
