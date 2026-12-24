
#pragma once

#include <string>

using namespace std;

namespace mygit {
    namespace core {

        class TrackedFile {
        private:
            string path;
            string contentHash;
            string sourceCommitId;
            bool isPhysicalCopy;

        public:
            TrackedFile();

            TrackedFile(
                const string& path,
                const string& contentHash,
                const string& sourceCommitId,
                bool isPhysicalCopy
            );

            string getPath() const;
            string getContentHash() const;
            string getSourceCommitId() const;
            bool hasPhysicalCopy() const;

            void setPath(const string& path);
            void setContentHash(const string& contentHash);
            void setSourceCommitId(const string& sourceCommitId);
            void setPhysicalCopy(bool isPhysicalCopy);
        };

    }
}
