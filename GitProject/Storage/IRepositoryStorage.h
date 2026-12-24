
#pragma once

#include <string>
#include <vector>

#include "../Core/Config.h"
#include "../Core/Commit.h"
#include "../Core/StagingArea.h"

using namespace std;

namespace mygit::storage
{
    class IRepositoryStorage
    {
    public:
        virtual ~IRepositoryStorage() = default;

        virtual void initialize() = 0;

        virtual void saveConfig(const core::Config& config) = 0;
        virtual core::Config loadConfig() const = 0;

        virtual void saveHead(const string& head) = 0;
        virtual string loadHead() const = 0;

        virtual void saveBranchRef(
            const string& branchName,
            const string& commitId
        ) = 0;

        virtual string loadBranchRef(
            const string& branchName
        ) const = 0;

        virtual void saveCommit(const core::Commit& commit) = 0;
        virtual core::Commit loadCommit(const string& commitId) const = 0;

        virtual string readWorkingFile(const string& path) const = 0;
        virtual void removeWorkingFile(const string& path) = 0;
        virtual vector<string> listWorkingFiles() const = 0;

        virtual void saveBlob(
            const string& hash,
            const string& content
        ) = 0;

        virtual string loadBlob(const string& hash) const = 0;

        virtual void saveStagingArea(
            const core::StagingArea& stagingArea
        ) = 0;

        virtual core::StagingArea loadStagingArea() const = 0;
    };
}
