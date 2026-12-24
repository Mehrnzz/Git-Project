
#include "WorkspaceService.h"

#include "../Algorithms/Hasher.h"

#include <algorithm>
#include <stdexcept>
#include <sstream>
#include <filesystem>

namespace
{
    bool isIgnoredPath(const string& path)
    {
        namespace fs = std::filesystem;

        fs::path filePath(path);

        for (const auto& part : filePath)
        {
            string name = part.string();

            if (name == ".vs" ||
                name == ".mygit" ||
                name == ".git" ||
                name == "x64" ||
                name == "Debug" ||
                name == "Release" ||
                name == "ipch")
            {
                return true;
            }
        }

        string extension = filePath.extension().string();

        return extension == ".obj" ||
            extension == ".pdb" ||
            extension == ".ilk" ||
            extension == ".pch" ||
            extension == ".ipch" ||
            extension == ".sdf" ||
            extension == ".db" ||
            extension == ".vsidx" ||
            extension == ".exe";
    }
}

namespace mygit::service
{
    WorkspaceService::WorkspaceService(
        storage::IRepositoryStorage& storage
    )
        : storage(storage)
    {
    }

    bool WorkspaceService::isTracked(const string& path) const
    {
        string head = storage.loadHead();

        if (head.find("ref: ") != 0)
        {
            return false;
        }

        string branchName = head.substr(5);

        while (!branchName.empty() &&
            (branchName.back() == '\n' || branchName.back() == '\r'))
        {
            branchName.pop_back();
        }

        string commitId = storage.loadBranchRef(branchName);

        while (!commitId.empty() &&
            (commitId.back() == '\n' || commitId.back() == '\r'))
        {
            commitId.pop_back();
        }

        if (commitId.empty())
        {
            return false;
        }

        core::Commit commit = storage.loadCommit(commitId);

        const auto& files = commit.getFiles();

        return find_if(
            files.begin(),
            files.end(),
            [&](const core::TrackedFile& file)
            {
                return file.getPath() == path;
            }
        ) != files.end();
    }

    void WorkspaceService::addFile(const string& path)
    {
        if (path.empty())
        {
            throw runtime_error("File path cannot be empty.");
        }

        if (isIgnoredPath(path))
        {
            throw runtime_error("This file is ignored: " + path);
        }

        string content = storage.readWorkingFile(path);
        string contentHash = Hasher::hashBlob(content);

        storage.saveBlob(contentHash, content);

        core::StagingArea stagingArea = storage.loadStagingArea();

        string changeType = isTracked(path) ? "MODIFIED" : "ADDED";

        stagingArea.addOrUpdate(
            path,
            changeType,
            contentHash
        );

        storage.saveStagingArea(stagingArea);
    }

    void WorkspaceService::removeFile(const string& path)
    {
        if (path.empty())
        {
            throw runtime_error("File path cannot be empty.");
        }

        core::StagingArea stagingArea = storage.loadStagingArea();

        if (!isTracked(path))
        {
            if (!stagingArea.remove(path))
            {
                throw runtime_error("File is not tracked: " + path);
            }

            storage.saveStagingArea(stagingArea);
            return;
        }

        stagingArea.markDeleted(path);
        storage.saveStagingArea(stagingArea);
    }

    string WorkspaceService::getStatus() const
    {
        string head = storage.loadHead();

        if (head.find("ref: ") != 0)
        {
            throw runtime_error("Invalid HEAD reference.");
        }

        string branchName = head.substr(5);

        while (!branchName.empty() &&
            (branchName.back() == '\n' || branchName.back() == '\r'))
        {
            branchName.pop_back();
        }

        if (branchName.empty())
        {
            throw runtime_error("Branch name is empty.");
        }

        string commitId = storage.loadBranchRef(branchName);

        while (!commitId.empty() &&
            (commitId.back() == '\n' || commitId.back() == '\r'))
        {
            commitId.pop_back();
        }

        vector<core::TrackedFile> trackedFiles;

        if (!commitId.empty())
        {
            core::Commit commit = storage.loadCommit(commitId);
            trackedFiles = commit.getFiles();
        }

        core::StagingArea stagingArea = storage.loadStagingArea();

        vector<string> workingFiles = storage.listWorkingFiles();

        workingFiles.erase(
            remove_if(
                workingFiles.begin(),
                workingFiles.end(),
                [](const string& path)
                {
                    return isIgnoredPath(path);
                }
            ),
            workingFiles.end()
        );

        ostringstream output;

        output << "On branch " << branchName << "\n";

        bool hasStaged = false;

        for (const auto& file : stagingArea.getFiles())
        {
            if (!hasStaged)
            {
                output << "\nChanges to be committed:\n";
                hasStaged = true;
            }

            output << "    " << file.changeType
                << ": " << file.path << "\n";
        }

        bool hasModified = false;
        bool hasDeleted = false;

        for (const auto& file : trackedFiles)
        {
            bool staged = false;

            for (const auto& stagedFile : stagingArea.getFiles())
            {
                if (stagedFile.path == file.getPath())
                {
                    staged = true;
                    break;
                }
            }

            if (staged)
            {
                continue;
            }

            auto workingFile = find(
                workingFiles.begin(),
                workingFiles.end(),
                file.getPath()
            );

            if (workingFile == workingFiles.end())
            {
                if (!hasDeleted)
                {
                    output << "\nDeleted:\n";
                    hasDeleted = true;
                }

                output << "    " << file.getPath() << "\n";
                continue;
            }

            string content = storage.readWorkingFile(file.getPath());
            string hash = Hasher::hashBlob(content);

            if (hash != file.getContentHash())
            {
                if (!hasModified)
                {
                    output << "\nModified:\n";
                    hasModified = true;
                }

                output << "    " << file.getPath() << "\n";
            }
        }

        bool hasUntracked = false;

        for (const auto& path : workingFiles)
        {
            bool tracked = false;
            bool staged = false;

            for (const auto& file : trackedFiles)
            {
                if (file.getPath() == path)
                {
                    tracked = true;
                    break;
                }
            }

            for (const auto& file : stagingArea.getFiles())
            {
                if (file.path == path)
                {
                    staged = true;
                    break;
                }
            }

            if (!tracked && !staged)
            {
                if (!hasUntracked)
                {
                    output << "\nUntracked:\n";
                    hasUntracked = true;
                }

                output << "    " << path << "\n";
            }
        }

        if (!hasStaged && !hasModified &&
            !hasDeleted && !hasUntracked)
        {
            output << "\nWorking tree clean.\n";
        }

        return output.str();
    }
}
