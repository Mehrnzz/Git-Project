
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

    string normalizePath(string path)
    {
        replace(path.begin(), path.end(), '\\', '/');

        while (path.rfind("./", 0) == 0)
        {
            path.erase(0, 2);
        }

        while (path.size() > 1 && path.back() == '/')
        {
            path.pop_back();
        }

        return path;
    }

    bool isInsidePath(const string& filePath, const string& targetPath)
    {
        if (targetPath == "." || targetPath.empty())
        {
            return true;
        }

        if (filePath == targetPath)
        {
            return true;
        }

        return filePath.size() > targetPath.size() &&
            filePath.compare(0, targetPath.size(), targetPath) == 0 &&
            filePath[targetPath.size()] == '/';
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
                return normalizePath(file.getPath()) == normalizePath(path);
            }
        ) != files.end();
    }

    void WorkspaceService::addFile(const string& path)
    {
        if (path.empty())
        {
            throw runtime_error("File path cannot be empty.");
        }

        string targetPath = normalizePath(path);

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

        vector<string> workingFiles = storage.listWorkingFiles();

        workingFiles.erase(
            remove_if(
                workingFiles.begin(),
                workingFiles.end(),
                [](const string& file)
                {
                    return isIgnoredPath(file);
                }
            ),
            workingFiles.end()
        );

        core::StagingArea stagingArea = storage.loadStagingArea();
        bool matched = false;

        for (const auto& filePath : workingFiles)
        {
            string normalizedFilePath = normalizePath(filePath);

            if (!isInsidePath(normalizedFilePath, targetPath))
            {
                continue;
            }

            matched = true;

            string content = storage.readWorkingFile(filePath);
            string contentHash = Hasher::hashBlob(content);

            auto tracked = find_if(
                trackedFiles.begin(),
                trackedFiles.end(),
                [&](const core::TrackedFile& file)
                {
                    return normalizePath(file.getPath()) == normalizedFilePath;
                }
            );

            if (tracked != trackedFiles.end() &&
                tracked->getContentHash() == contentHash)
            {
                stagingArea.remove(filePath);
                continue;
            }

            storage.saveBlob(contentHash, content);

            string changeType =
                tracked != trackedFiles.end() ? "MODIFIED" : "ADDED";

            stagingArea.addOrUpdate(
                filePath,
                changeType,
                contentHash
            );
        }

        for (const auto& file : trackedFiles)
        {
            string trackedPath = normalizePath(file.getPath());

            if (!isInsidePath(trackedPath, targetPath))
            {
                continue;
            }

            auto workingFile = find_if(
                workingFiles.begin(),
                workingFiles.end(),
                [&](const string& currentPath)
                {
                    return normalizePath(currentPath) == trackedPath;
                }
            );

            if (workingFile == workingFiles.end())
            {
                matched = true;
                stagingArea.markDeleted(file.getPath());
            }
        }

        const auto stagedFiles = stagingArea.getFiles();

        for (const auto& stagedFile : stagedFiles)
        {
            if (stagedFile.changeType != "ADDED" ||
                !isInsidePath(normalizePath(stagedFile.path), targetPath))
            {
                continue;
            }

            auto workingFile = find(
                workingFiles.begin(),
                workingFiles.end(),
                stagedFile.path
            );

            if (workingFile == workingFiles.end())
            {
                stagingArea.remove(stagedFile.path);
            }
        }

        if (!matched)
        {
            throw runtime_error("No matching files found: " + path);
        }

        storage.saveStagingArea(stagingArea);
    }

    void WorkspaceService::removeFile(const string& path)
    {
        if (path.empty())
        {
            throw runtime_error("File path cannot be empty.");
        }

        string normalizedPath = normalizePath(path);
        filesystem::path relativePath(normalizedPath);

        if (relativePath.is_absolute())
        {
            throw runtime_error("Absolute paths are not allowed.");
        }

        for (const auto& part : relativePath)
        {
            if (part == ".." || part == ".mygit")
            {
                throw runtime_error("Invalid file path.");
            }
        }

        if (isIgnoredPath(normalizedPath))
        {
            throw runtime_error("This path cannot be removed.");
        }

        core::StagingArea stagingArea = storage.loadStagingArea();
        bool tracked = isTracked(normalizedPath);

        auto stagedFile = find_if(
            stagingArea.getFiles().begin(),
            stagingArea.getFiles().end(),
            [&](const core::StagedFile& file)
            {
                return normalizePath(file.path) == normalizedPath;
            }
        );

        bool staged = stagedFile != stagingArea.getFiles().end();

        if (!tracked && !staged)
        {
            throw runtime_error("File is not tracked or staged: " + path);
        }

        if (!tracked && stagedFile->changeType != "ADDED")
        {
            throw runtime_error("File is not tracked or staged as a new file: " + path);
        }

        string stagedPath = staged ? stagedFile->path : normalizedPath;

        storage.removeWorkingFile(normalizedPath);

        if (tracked)
        {
            stagingArea.markDeleted(normalizedPath);
        }
        else
        {
            stagingArea.remove(stagedPath);
        }

        storage.saveStagingArea(stagingArea);
    }

    vector<string> WorkspaceService::listTrackedFiles() const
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

        vector<string> result;

        if (!commitId.empty())
        {
            core::Commit commit = storage.loadCommit(commitId);

            for (const auto& file : commit.getFiles())
            {
                result.push_back(file.getPath());
            }
        }

        core::StagingArea stagingArea = storage.loadStagingArea();

        for (const auto& file : stagingArea.getFiles())
        {
            auto existing = find(
                result.begin(),
                result.end(),
                file.path
            );

            if (file.changeType == "DELETED")
            {
                if (existing != result.end())
                {
                    result.erase(existing);
                }
            }
            else if (existing == result.end())
            {
                result.push_back(file.path);
            }
        }

        sort(result.begin(), result.end());

        return result;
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
            if (stagingArea.contains(file.getPath()))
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

            for (const auto& file : trackedFiles)
            {
                if (file.getPath() == path)
                {
                    tracked = true;
                    break;
                }
            }

            bool staged = stagingArea.contains(path);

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
