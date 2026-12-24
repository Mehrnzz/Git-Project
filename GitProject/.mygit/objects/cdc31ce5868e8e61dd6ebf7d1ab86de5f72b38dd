
#include "FileManager.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

namespace mygit::storage
{
    bool FileManager::exists(const string& path)
    {
        return filesystem::exists(path);
    }

    void FileManager::createDirectory(const string& path)
    {
        filesystem::create_directories(path);
    }

    string FileManager::readFile(const string& path)
    {
        ifstream file(path, ios::binary);

        if (!file.is_open())
        {
            throw runtime_error("Cannot open file for reading");
        }

        stringstream buffer;
        buffer << file.rdbuf();

        return buffer.str();
    }

    void FileManager::writeFile(
        const string& path,
        const string& content)
    {
        filesystem::path filePath(path);

        if (filePath.has_parent_path())
        {
            filesystem::create_directories(
                filePath.parent_path()
            );
        }

        ofstream file(path, ios::binary);

        if (!file.is_open())
        {
            throw runtime_error("Cannot open file for writing");
        }

        file << content;

        if (!file)
        {
            throw runtime_error("File writing failed");
        }
    }

    void FileManager::copyFile(
        const string& source,
        const string& destination)
    {
        filesystem::path destinationPath(destination);

        if (destinationPath.has_parent_path())
        {
            filesystem::create_directories(
                destinationPath.parent_path()
            );
        }

        filesystem::copy_file(
            source,
            destination,
            filesystem::copy_options::overwrite_existing
        );
    }

    void FileManager::removeFile(const string& path)
    {
        filesystem::remove(path);
    }

    void FileManager::removeDirectory(const string& path)
    {
        filesystem::remove_all(path);
    }
}
