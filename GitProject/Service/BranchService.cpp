#include "BranchService.h"
#include <stdexcept>

namespace mygit::service
{
    BranchService::BranchService(
        storage::IRepositoryStorage& storage,
        core::RefTable& refTable
    )
        : storage(storage), refTable(refTable)
    {
    }

    void BranchService::createBranch(const string& branchName)
    {
        if (branchName.empty())
        {
            throw runtime_error("Branch name cannot be empty.");
        }

        if (refTable.contains(branchName))
        {
            throw runtime_error("Branch already exists.");
        }

        string head = storage.loadHead();

        if (head.find("ref: ") != 0)
        {
            throw runtime_error("Cannot create branch in detached HEAD state.");
        }

        string currentBranch = head.substr(5);

        string currentCommit =
            storage.loadBranchRef(currentBranch);

        storage.saveBranchRef(branchName, currentCommit);

        refTable.addReference(branchName, currentCommit);
    }

    void BranchService::checkoutBranch(const string& branchName)
    {
        if (!refTable.contains(branchName))
        {
            throw runtime_error("Branch does not exist.");
        }

        storage.saveHead("ref: " + branchName);
    }
}