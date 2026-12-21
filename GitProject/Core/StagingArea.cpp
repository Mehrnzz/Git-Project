
#include "StagingArea.h"

namespace mygit {
    namespace core {

        StagingArea::StagingArea() {
            stagedFiles.clear();
        }

        void StagingArea::addOrUpdate(
            const string& path,
            const string& changeType,
            const string& contentHash
        ) {
            for (int i = 0; i < stagedFiles.size(); i++) {
                if (stagedFiles[i].path == path) {
                    stagedFiles[i].changeType = changeType;
                    stagedFiles[i].contentHash = contentHash;
                    return;
                }
            }

            StagedFile file;
            file.path = path;
            file.changeType = changeType;
            file.contentHash = contentHash;

            stagedFiles.push_back(file);
        }

        void StagingArea::markDeleted(const string& path) {
            addOrUpdate(path, "DELETED", "");
        }

        bool StagingArea::remove(const string& path) {
            for (int i = 0; i < stagedFiles.size(); i++) {
                if (stagedFiles[i].path == path) {
                    stagedFiles.erase(stagedFiles.begin() + i);
                    return true;
                }
            }

            return false;
        }

        bool StagingArea::contains(const string& path) const {
            for (int i = 0; i < stagedFiles.size(); i++) {
                if (stagedFiles[i].path == path) {
                    return true;
                }
            }

            return false;
        }

        bool StagingArea::isEmpty() const {
            return stagedFiles.empty();
        }

        int StagingArea::size() const {
            return static_cast<int>(stagedFiles.size());
        }

        const vector<StagedFile>& StagingArea::getFiles() const {
            return stagedFiles;
        }

        void StagingArea::clear() {
            stagedFiles.clear();
        }

    }
}
