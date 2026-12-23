#pragma once

#include <string>
#include "../Storage/IRepositoryStorage.h"
#include "../Core/RefTable.h"

using namespace std;

namespace mygit::service
{
    class BranchService
    {
    private:
        storage::IRepositoryStorage& storage;
        core::RefTable& refTable;

    public:
        BranchService(
            storage::IRepositoryStorage& storage,
            core::RefTable& refTable
        );

        void createBranch(const string& branchName);

        void checkoutBranch(const string& branchName);
    };
}