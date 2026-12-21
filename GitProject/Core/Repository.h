
#pragma once

#include <string>

using namespace std;

namespace mygit {
    namespace core {

        class Repository {
        private:
            string workingAreaPath;
            string metadataPath;
            bool initialized;

        public:
            Repository();

            explicit Repository(const string& workingAreaPath);

            string getWorkingAreaPath() const;
            string getMetadataPath() const;

            bool isInitialized() const;

            void setWorkingAreaPath(const string& path);
            void setMetadataPath(const string& path);

            void setInitialized(bool initialized);
        };

    }
}
