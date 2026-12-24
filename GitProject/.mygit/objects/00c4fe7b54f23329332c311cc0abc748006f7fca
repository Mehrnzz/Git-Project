
#include "Commit.h"

namespace mygit {
    namespace core {

        Commit::Commit() {
            id = "";
            message = "";
            authorName = "";
            authorEmail = "";
            date = "";
            parentId = "";
        }

        Commit::Commit(
            const string& id,
            const string& message,
            const string& authorName,
            const string& authorEmail,
            const string& date,
            const string& parentId
        ) {
            this->id = id;
            this->message = message;
            this->authorName = authorName;
            this->authorEmail = authorEmail;
            this->date = date;
            this->parentId = parentId;
        }

        string Commit::getId() const {
            return id;
        }

        string Commit::getMessage() const {
            return message;
        }

        string Commit::getAuthorName() const {
            return authorName;
        }

        string Commit::getAuthorEmail() const {
            return authorEmail;
        }

        string Commit::getDate() const {
            return date;
        }

        string Commit::getParentId() const {
            return parentId;
        }

        const vector<TrackedFile>& Commit::getFiles() const {
            return files;
        }

        void Commit::setMessage(const string& message) {
            this->message = message;
        }

        void Commit::setParentId(const string& parentId) {
            this->parentId = parentId;
        }

        void Commit::addFile(const TrackedFile& file) {
            files.push_back(file);
        }

    }
}
