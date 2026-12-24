
#pragma once

#include <string>
#include <vector>
#include "../Storage/IRepositoryStorage.h"

using namespace std;

namespace mygit::service
{
    class WorkspaceService
    {
    private:
        storage::IRepositoryStorage& storage;

        bool isTracked(const string& path) const;

    public:
        explicit WorkspaceService(storage::IRepositoryStorage& storage);

        void addFile(const string& path);
        void removeFile(const string& path);
        vector<string> listTrackedFiles() const;
        string getStatus() const;
    };
}
