#pragma once

#include <string>
#include "../Storage/IRepositoryStorage.h"

using namespace std;

namespace mygit::service
{
    class RepositoryService
    {
    private:
        storage::IRepositoryStorage& storage;

    public:
        explicit RepositoryService(
            storage::IRepositoryStorage& storage
        );

        void initializeRepository();

        void registerUser(
            const string& name,
            const string& email
        );
    };
}