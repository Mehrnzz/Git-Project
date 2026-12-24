
#pragma once

#include <string>
#include "../Storage/IRepositoryStorage.h"

using namespace std;

namespace mygit::service
{
    class CommitService
    {
    private:
        storage::IRepositoryStorage& storage;

        string getCurrentDate() const;

    public:
        explicit CommitService(storage::IRepositoryStorage& storage);

        string createCommit(const string& message);
    };
}
