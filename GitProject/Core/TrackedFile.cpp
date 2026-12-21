
#include "TrackedFile.h"

namespace mygit {
    namespace core {

        TrackedFile::TrackedFile() {
            path = "";
            contentHash = "";
            sourceCommitId = "";
            isPhysicalCopy = false;
        }

        TrackedFile::TrackedFile(
            const string& path,
            const string& contentHash,
            const string& sourceCommitId,
            bool isPhysicalCopy
        ) {
            this->path = path;
            this->contentHash = contentHash;
            this->sourceCommitId = sourceCommitId;
            this->isPhysicalCopy = isPhysicalCopy;
        }

        string TrackedFile::getPath() const {
            return path;
        }

        string TrackedFile::getContentHash() const {
            return contentHash;
        }

        string TrackedFile::getSourceCommitId() const {
            return sourceCommitId;
        }

        bool TrackedFile::hasPhysicalCopy() const {
            return isPhysicalCopy;
        }

        void TrackedFile::setPath(const string& path) {
            this->path = path;
        }

        void TrackedFile::setContentHash(const string& contentHash) {
            this->contentHash = contentHash;
        }

        void TrackedFile::setSourceCommitId(const string& sourceCommitId) {
            this->sourceCommitId = sourceCommitId;
        }

        void TrackedFile::setPhysicalCopy(bool isPhysicalCopy) {
            this->isPhysicalCopy = isPhysicalCopy;
        }

    }
}
