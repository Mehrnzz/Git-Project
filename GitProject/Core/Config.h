
#pragma once

#include <string>

using namespace std;

namespace mygit {
    namespace core {

        class Config {
        private:
            string userName;
            string userEmail;
            string remotePath;

        public:
            Config();

            void setUser(const string& name, const string& email);

            void setUserName(const string& name);
            void setUserEmail(const string& email);
            void setRemotePath(const string& path);

            string getUserName() const;
            string getUserEmail() const;
            string getRemotePath() const;

            bool isRegistered() const;
            bool isValidEmail() const;
        };

    }
}
