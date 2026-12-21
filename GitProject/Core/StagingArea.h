
#pragma once

#include <string>
#include <vector>

using namespace std;

namespace mygit {
    namespace core {

        struct StagedFile {
            string path;
            string changeType;
            string contentHash;
        };

        class StagingArea {
        private:
            vector<StagedFile> stagedFiles;

        public:
            StagingArea();

            void addOrUpdate(
                const string& path,
                const string& changeType,
                const string& contentHash
            );

            void markDeleted(const string& path);

            bool remove(const string& path);

            bool contains(const string& path) const;

            bool isEmpty() const;

            int size() const;

            const vector<StagedFile>& getFiles() const;

            void clear();
        };

    }
}
