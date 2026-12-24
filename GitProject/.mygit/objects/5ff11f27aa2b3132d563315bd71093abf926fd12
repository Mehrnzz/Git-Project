
#include "Repository.h"

namespace mygit {
    namespace core {

        Repository::Repository() {
            workingAreaPath = "";
            metadataPath = "";
            initialized = false;
        }

        Repository::Repository(const string& workingAreaPath) {
            this->workingAreaPath = workingAreaPath;
            metadataPath = workingAreaPath + "/.mygit";
            initialized = false;
        }

        string Repository::getWorkingAreaPath() const {
            return workingAreaPath;
        }

        string Repository::getMetadataPath() const {
            return metadataPath;
        }

        bool Repository::isInitialized() const {
            return initialized;
        }

        void Repository::setWorkingAreaPath(const string& path) {
            workingAreaPath = path;
        }

        void Repository::setMetadataPath(const string& path) {
            metadataPath = path;
        }

        void Repository::setInitialized(bool initialized) {
            this->initialized = initialized;
        }

    }
}
