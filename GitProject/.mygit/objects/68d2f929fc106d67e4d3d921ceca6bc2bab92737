
#include "CommitService.h"

#include "../Algorithms/Hasher.h"

#include <algorithm>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace mygit::service
{
    CommitService::CommitService(
        storage::IRepositoryStorage& storage
    )
        : storage(storage)
    {
    }

    string CommitService::getCurrentDate() const
    {
        auto now = chrono::system_clock::now();
        time_t currentTime = chrono::system_clock::to_time_t(now);

        tm localTime{};

        localtime_s(&localTime, &currentTime);

        ostringstream stream;

        stream << put_time(&localTime, "%Y-%m-%d %H:%M:%S");

        return stream.str();
    }

    string CommitService::createCommit(const string& message)
    {
        if (message.empty())
        {
            throw runtime_error("Commit message cannot be empty.");
        }

        core::Config config = storage.loadConfig();

        if (!config.isRegistered() || !config.isValidEmail())
        {
            throw runtime_error("User is not registered or email is invalid.");
        }

        string head = storage.loadHead();

        if (head.find("ref: ") != 0)
        {
            throw runtime_error("Cannot commit in detached HEAD state.");
        }

        string branchName = head.substr(5);

        while (!branchName.empty() &&
            (branchName.back() == '\n' || branchName.back() == '\r'))
        {
            branchName.pop_back();
        }

        if (branchName.empty())
        {
            throw runtime_error("Invalid HEAD reference.");
        }

        string parentId = storage.loadBranchRef(branchName);

        while (!parentId.empty() &&
            (parentId.back() == '\n' || parentId.back() == '\r'))
        {
            parentId.pop_back();
        }

        core::StagingArea stagingArea = storage.loadStagingArea();

        if (stagingArea.isEmpty())
        {
            throw runtime_error("Nothing to commit.");
        }

        vector<core::TrackedFile> trackedFiles;

        if (!parentId.empty())
        {
            core::Commit parentCommit = storage.loadCommit(parentId);
            trackedFiles = parentCommit.getFiles();
        }

        for (const auto& stagedFile : stagingArea.getFiles())
        {
            auto existing = find_if(
                trackedFiles.begin(),
                trackedFiles.end(),
                [&](const core::TrackedFile& file)
                {
                    return file.getPath() == stagedFile.path;
                }
            );

            if (stagedFile.changeType == "DELETED")
            {
                if (existing != trackedFiles.end())
                {
                    trackedFiles.erase(existing);
                }

                continue;
            }

            string content = storage.readWorkingFile(stagedFile.path);
            string contentHash = Hasher::hashBlob(content);

            storage.saveBlob(contentHash, content);

            core::TrackedFile trackedFile(
                stagedFile.path,
                contentHash,
                "",
                true
            );

            if (existing != trackedFiles.end())
            {
                *existing = trackedFile;
            }
            else
            {
                trackedFiles.push_back(trackedFile);
            }
        }

        string date = getCurrentDate();

        ostringstream commitContent;

        commitContent << quoted(message) << "\n";
        commitContent << quoted(config.getUserName()) << "\n";
        commitContent << quoted(config.getUserEmail()) << "\n";
        commitContent << quoted(date) << "\n";
        commitContent << quoted(parentId) << "\n";
        commitContent << trackedFiles.size() << "\n";

        for (const auto& file : trackedFiles)
        {
            commitContent << quoted(file.getPath()) << "\n";
            commitContent << quoted(file.getContentHash()) << "\n";
        }

        string commitId = Hasher::hashCommit(commitContent.str());

        core::Commit commit(
            commitId,
            message,
            config.getUserName(),
            config.getUserEmail(),
            date,
            parentId
        );

        for (const auto& file : trackedFiles)
        {
            core::TrackedFile finalFile(
                file.getPath(),
                file.getContentHash(),
                file.getSourceCommitId().empty()
                ? commitId
                : file.getSourceCommitId(),
                file.getSourceCommitId().empty()
            );

            commit.addFile(finalFile);
        }

        storage.saveCommit(commit);
        storage.saveBranchRef(branchName, commitId);

        stagingArea.clear();
        storage.saveStagingArea(stagingArea);

        return commitId;
    }
}
