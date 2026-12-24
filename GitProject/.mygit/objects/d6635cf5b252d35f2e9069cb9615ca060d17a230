
#pragma once

#include <string>
#include <vector>
#include "../Core/Commit.h"
#include "../Storage/IRepositoryStorage.h"

using namespace std;

namespace mygit::service
{
    class HistoryService
    {
    private:
        storage::IRepositoryStorage& storage;

    public:
        explicit HistoryService(storage::IRepositoryStorage& storage);

        vector<core::Commit> getHistory() const;
    };
}
