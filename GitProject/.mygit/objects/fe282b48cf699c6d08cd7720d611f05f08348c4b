
#pragma once

#include <string>

using namespace std;

namespace mygit {
    namespace core {

        class Conflict {
        private:
            string filePath;
            string oursContent;
            string theirsContent;
            bool resolved;

        public:
            Conflict();

            Conflict(
                const string& filePath,
                const string& oursContent,
                const string& theirsContent
            );

            string getFilePath() const;
            string getOursContent() const;
            string getTheirsContent() const;

            bool isResolved() const;

            void setOursContent(const string& content);
            void setTheirsContent(const string& content);

            void resolve(const string& content);
        };

    }
}
