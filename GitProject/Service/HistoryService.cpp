
#include "HistoryService.h"

#include <stdexcept>
#include <unordered_set>

namespace mygit::service
{
    HistoryService::HistoryService(
        storage::IRepositoryStorage& storage
    )
        : storage(storage)
    {
    }

    vector<core::Commit> HistoryService::getHistory() const
    {
        string head = storage.loadHead();

        if (head.find("ref: ") != 0)
        {
            throw runtime_error("Invalid HEAD reference.");
        }

        string branchName = head.substr(5);

        while (!branchName.empty() &&
            (branchName.back() == '\n' || branchName.back() == '\r'))
        {
            branchName.pop_back();
        }

        if (branchName.empty())
        {
            throw runtime_error("Branch name is empty.");
        }

        string commitId = storage.loadBranchRef(branchName);

        while (!commitId.empty() &&
            (commitId.back() == '\n' || commitId.back() == '\r'))
        {
            commitId.pop_back();
        }

        vector<core::Commit> history;
        unordered_set<string> visited;

        while (!commitId.empty())
        {
            if (!visited.insert(commitId).second)
            {
                throw runtime_error("Commit history contains a cycle.");
            }

            core::Commit commit = storage.loadCommit(commitId);

            history.push_back(commit);

            commitId = commit.getParentId();
        }

        return history;
    }
}
