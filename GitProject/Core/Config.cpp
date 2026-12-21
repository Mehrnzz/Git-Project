
#include "Config.h"

namespace mygit {
    namespace core {

        Config::Config() {
            userName = "";
            userEmail = "";
            remotePath = "";
        }

        void Config::setUser(const string& name, const string& email) {
            userName = name;
            userEmail = email;
        }

        void Config::setUserName(const string& name) {
            userName = name;
        }

        void Config::setUserEmail(const string& email) {
            userEmail = email;
        }

        void Config::setRemotePath(const string& path) {
            remotePath = path;
        }

        string Config::getUserName() const {
            return userName;
        }

        string Config::getUserEmail() const {
            return userEmail;
        }

        string Config::getRemotePath() const {
            return remotePath;
        }

        bool Config::isRegistered() const {
            return !userName.empty() && !userEmail.empty();
        }

        bool Config::isValidEmail() const {
            return userEmail.find('@') != string::npos;
        }

    }
}
