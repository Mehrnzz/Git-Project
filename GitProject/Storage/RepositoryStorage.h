
#pragma once

#include "IRepositoryStorage.h"
#include "../Core/Commit.h"
#include "../Core/StagingArea.h"

using namespace std;

namespace mygit::storage
{
    class RepositoryStorage : public IRepositoryStorage
    {
    private:
        string metadataPath;

    public:
        explicit RepositoryStorage(const string& metadataPath);

        void initialize() override;

        void saveConfig(const core::Config& config) override;
        core::Config loadConfig() const override;

        void saveHead(const string& head) override;
        string loadHead() const override;

        void saveBranchRef(
            const string& branchName,
            const string& commitId
        ) override;

        string loadBranchRef(
            const string& branchName
        ) const override;

        void saveCommit(const core::Commit& commit) override;
        core::Commit loadCommit(const string& commitId) const override;

        string readWorkingFile(const string& path) const override;
        void removeWorkingFile(const string& path) override;
        vector<string> listWorkingFiles() const override;

        void saveBlob(
            const string& hash,
            const string& content
        ) override;

        string loadBlob(const string& hash) const override;

        void saveStagingArea(
            const core::StagingArea& stagingArea
        ) override;

        core::StagingArea loadStagingArea() const override;

        string getMetadataPath() const;
    };
}
