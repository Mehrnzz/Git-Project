
#pragma once

#include <string>
#include <filesystem>

using namespace std;

namespace mygit::storage
{
    class FileManager
    {
    public:
        static bool exists(const string& path);

        static void createDirectory(const string& path);

        static string readFile(const string& path);

        static void writeFile(
            const string& path,
            const string& content
        );

        static void copyFile(
            const string& source,
            const string& destination
        );

        static void removeFile(const string& path);

        static void removeDirectory(const string& path);
    };
}
