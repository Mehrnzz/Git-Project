
#include "RepositoryStorage.h"
#include "FileManager.h"

#include <stdexcept>
#include <sstream>
#include <iomanip>
#include <filesystem>
#include <algorithm>

using namespace std;

namespace mygit::storage
{
    RepositoryStorage::RepositoryStorage(const string& metadataPath)
    {
        this->metadataPath = metadataPath;
    }

    void RepositoryStorage::initialize()
    {
        if (FileManager::exists(metadataPath))
        {
            throw runtime_error("Repository already exists");
        }

        FileManager::createDirectory(metadataPath);
        FileManager::createDirectory(metadataPath + "/commits");
        FileManager::createDirectory(metadataPath + "/objects");
        FileManager::createDirectory(metadataPath + "/staging");
        FileManager::createDirectory(metadataPath + "/refs");
        FileManager::createDirectory(metadataPath + "/refs/heads");
        FileManager::createDirectory(metadataPath + "/pull-requests");

        saveHead("ref: main");

        FileManager::writeFile(metadataPath + "/refs/heads/main", "");
        FileManager::writeFile(metadataPath + "/MERGE_STATE", "");
        FileManager::writeFile(metadataPath + "/staging/index", "0\n");
    }

    void RepositoryStorage::saveConfig(const core::Config& config)
    {
        string content;
        content += "user.name=" + config.getUserName() + "\n";
        content += "user.email=" + config.getUserEmail() + "\n";
        content += "remote.path=" + config.getRemotePath() + "\n";

        FileManager::writeFile(metadataPath + "/config", content);
    }

    core::Config RepositoryStorage::loadConfig() const
    {
        core::Config config;
        string path = metadataPath + "/config";

        if (!FileManager::exists(path))
        {
            return config;
        }

        string content = FileManager::readFile(path);
        stringstream stream(content);
        string line;

        while (getline(stream, line))
        {
            size_t separator = line.find('=');

            if (separator == string::npos)
            {
                continue;
            }

            string key = line.substr(0, separator);
            string value = line.substr(separator + 1);

            if (key == "user.name")
                config.setUserName(value);
            else if (key == "user.email")
                config.setUserEmail(value);
            else if (key == "remote.path")
                config.setRemotePath(value);
        }

        return config;
    }

    void RepositoryStorage::saveHead(const string& head)
    {
        FileManager::writeFile(metadataPath + "/HEAD", head);
    }

    string RepositoryStorage::loadHead() const
    {
        return FileManager::readFile(metadataPath + "/HEAD");
    }

    void RepositoryStorage::saveBranchRef(
        const string& branchName,
        const string& commitId)
    {
        FileManager::writeFile(
            metadataPath + "/refs/heads/" + branchName,
            commitId
        );
    }

    string RepositoryStorage::loadBranchRef(const string& branchName) const
    {
        return FileManager::readFile(
            metadataPath + "/refs/heads/" + branchName
        );
    }

    string RepositoryStorage::getMetadataPath() const
    {
        return metadataPath;
    }

    void RepositoryStorage::saveCommit(const core::Commit& commit)
    {
        string commitPath = metadataPath + "/commits/" + commit.getId();
        FileManager::createDirectory(commitPath);

        stringstream stream;

        stream << quoted(commit.getId()) << "\n";
        stream << quoted(commit.getMessage()) << "\n";
        stream << quoted(commit.getAuthorName()) << "\n";
        stream << quoted(commit.getAuthorEmail()) << "\n";
        stream << quoted(commit.getDate()) << "\n";
        stream << quoted(commit.getParentId()) << "\n";

        const auto& files = commit.getFiles();
        stream << files.size() << "\n";

        for (const auto& file : files)
        {
            stream << quoted(file.getPath()) << "\n";
            stream << quoted(file.getContentHash()) << "\n";
            stream << quoted(file.getSourceCommitId()) << "\n";
            stream << file.hasPhysicalCopy() << "\n";
        }

        FileManager::writeFile(commitPath + "/metadata.txt", stream.str());
    }

    core::Commit RepositoryStorage::loadCommit(const string& commitId) const
    {
        string commitPath =
            metadataPath + "/commits/" + commitId + "/metadata.txt";

        if (!FileManager::exists(commitPath))
        {
            throw runtime_error("Commit not found: " + commitId);
        }

        string content = FileManager::readFile(commitPath);
        stringstream stream(content);

        string id;
        string message;
        string authorName;
        string authorEmail;
        string date;
        string parentId;

        stream >> quoted(id);
        stream >> quoted(message);
        stream >> quoted(authorName);
        stream >> quoted(authorEmail);
        stream >> quoted(date);
        stream >> quoted(parentId);

        core::Commit commit(
            id,
            message,
            authorName,
            authorEmail,
            date,
            parentId
        );

        size_t fileCount = 0;
        stream >> fileCount;

        for (size_t i = 0; i < fileCount; i++)
        {
            string path;
            string contentHash;
            string sourceCommitId;
            bool physicalCopy = false;

            stream >> quoted(path);
            stream >> quoted(contentHash);
            stream >> quoted(sourceCommitId);
            stream >> physicalCopy;

            core::TrackedFile file(
                path,
                contentHash,
                sourceCommitId,
                physicalCopy
            );

            commit.addFile(file);
        }

        return commit;
    }

    string RepositoryStorage::readWorkingFile(const string& path) const
    {
        filesystem::path root =
            filesystem::path(metadataPath).parent_path();

        filesystem::path filePath = root / path;

        if (!filesystem::exists(filePath) ||
            !filesystem::is_regular_file(filePath))
        {
            throw runtime_error("Working file not found: " + path);
        }

        return FileManager::readFile(filePath.string());
    }

    void RepositoryStorage::removeWorkingFile(const string& path)
    {
        namespace fs = std::filesystem;

        fs::path relativePath(path);

        if (relativePath.empty() || relativePath.is_absolute())
        {
            throw runtime_error("Invalid working file path.");
        }

        for (const auto& part : relativePath)
        {
            if (part == ".." || part == ".mygit")
            {
                throw runtime_error("Invalid working file path.");
            }
        }

        fs::path root = fs::path(metadataPath).parent_path();
        fs::path filePath = (root / relativePath).lexically_normal();

        if (!fs::exists(filePath) || !fs::is_regular_file(filePath))
        {
            throw runtime_error("Working file not found: " + path);
        }

        if (!fs::remove(filePath))
        {
            throw runtime_error("Could not remove working file: " + path);
        }
    }

    vector<string> RepositoryStorage::listWorkingFiles() const
    {
        filesystem::path root =
            filesystem::path(metadataPath).parent_path();

        vector<string> files;

        if (!filesystem::exists(root))
        {
            return files;
        }

        for (auto it = filesystem::recursive_directory_iterator(root);
            it != filesystem::recursive_directory_iterator();
            ++it)
        {
            if (it->is_directory() &&
                it->path().filename() == ".mygit")
            {
                it.disable_recursion_pending();
                continue;
            }

            if (it->is_regular_file())
            {
                filesystem::path relativePath =
                    filesystem::relative(it->path(), root);

                files.push_back(relativePath.generic_string());
            }
        }

        sort(files.begin(), files.end());

        return files;
    }

    void RepositoryStorage::saveBlob(
        const string& hash,
        const string& content)
    {
        string blobDirectory = metadataPath + "/objects";
        FileManager::createDirectory(blobDirectory);

        FileManager::writeFile(blobDirectory + "/" + hash, content);
    }

    string RepositoryStorage::loadBlob(const string& hash) const
    {
        string blobPath = metadataPath + "/objects/" + hash;

        if (!FileManager::exists(blobPath))
        {
            throw runtime_error("Blob not found: " + hash);
        }

        return FileManager::readFile(blobPath);
    }

    void RepositoryStorage::saveStagingArea(
        const core::StagingArea& stagingArea)
    {
        stringstream stream;
        const auto& files = stagingArea.getFiles();

        stream << files.size() << "\n";

        for (const auto& file : files)
        {
            stream << quoted(file.path) << "\n";
            stream << quoted(file.changeType) << "\n";
            stream << quoted(file.contentHash) << "\n";
        }

        FileManager::writeFile(
            metadataPath + "/staging/index",
            stream.str()
        );
    }

    core::StagingArea RepositoryStorage::loadStagingArea() const
    {
        core::StagingArea stagingArea;
        string stagingPath = metadataPath + "/staging/index";

        if (!FileManager::exists(stagingPath))
        {
            return stagingArea;
        }

        string content = FileManager::readFile(stagingPath);
        stringstream stream(content);

        size_t fileCount = 0;
        stream >> fileCount;

        for (size_t i = 0; i < fileCount; i++)
        {
            string path;
            string changeType;
            string contentHash;

            stream >> quoted(path);
            stream >> quoted(changeType);
            stream >> quoted(contentHash);

            stagingArea.addOrUpdate(path, changeType, contentHash);
        }

        return stagingArea;
    }
}
