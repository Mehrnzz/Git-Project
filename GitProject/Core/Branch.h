
#pragma once

#include <string>

using namespace std;

namespace mygit {
    namespace core {

        class Branch {
        private:
            string name;
            string headCommitId;

        public:
            Branch();

            Branch(
                const string& name,
                const string& headCommitId
            );

            string getName() const;
            string getHeadCommitId() const;

            void setName(const string& name);
            void setHeadCommitId(const string& headCommitId);

            bool isEmpty() const;
        };

    }
}
