
#pragma once

#include <string>
#include <vector>
#include "TrackedFile.h"

using namespace std;

namespace mygit {
    namespace core {

        class Commit {
        private:
            string id;
            string message;
            string authorName;
            string authorEmail;
            string date;
            string parentId;
            vector<TrackedFile> files;

        public:
            Commit();

            Commit(
                const string& id,
                const string& message,
                const string& authorName,
                const string& authorEmail,
                const string& date,
                const string& parentId
            );

            string getId() const;
            string getMessage() const;
            string getAuthorName() const;
            string getAuthorEmail() const;
            string getDate() const;
            string getParentId() const;

            const vector<TrackedFile>& getFiles() const;

            void setMessage(const string& message);
            void setParentId(const string& parentId);

            void addFile(const TrackedFile& file);
        };

    }
}
