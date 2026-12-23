#include "RepositoryService.h"

namespace mygit::service
{
    RepositoryService::RepositoryService(
        storage::IRepositoryStorage& storage
    )
        : storage(storage)
    {
    }

    void RepositoryService::initializeRepository()
    {
        storage.initialize();
    }

    void RepositoryService::registerUser(
        const string& name,
        const string& email
    )
    {
        core::Config config;

        config.setUser(name, email);

        storage.saveConfig(config);
    }
}