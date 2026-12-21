
#include "Conflict.h"

namespace mygit {
    namespace core {

        Conflict::Conflict() {
            filePath = "";
            oursContent = "";
            theirsContent = "";
            resolved = false;
        }

        Conflict::Conflict(
            const string& filePath,
            const string& oursContent,
            const string& theirsContent
        ) {
            this->filePath = filePath;
            this->oursContent = oursContent;
            this->theirsContent = theirsContent;
            resolved = false;
        }

        string Conflict::getFilePath() const {
            return filePath;
        }

        string Conflict::getOursContent() const {
            return oursContent;
        }

        string Conflict::getTheirsContent() const {
            return theirsContent;
        }

        bool Conflict::isResolved() const {
            return resolved;
        }

        void Conflict::setOursContent(const string& content) {
            oursContent = content;
        }

        void Conflict::setTheirsContent(const string& content) {
            theirsContent = content;
        }

        void Conflict::resolve(const string& content) {
            oursContent = content;
            theirsContent = "";
            resolved = true;
        }

    }
}
