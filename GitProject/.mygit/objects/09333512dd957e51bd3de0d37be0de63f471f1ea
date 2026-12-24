
#pragma once

#include "../Service/RepositoryService.h"
#include "../Service/WorkspaceService.h"
#include "../Service/CommitService.h"
#include "../Service/HistoryService.h"

#include <string>
#include <vector>

using namespace std;

namespace mygit::view
{
    class ConsoleView
    {
    private:
        service::RepositoryService& repositoryService;
        service::WorkspaceService& workspaceService;
        service::CommitService& commitService;
        service::HistoryService& historyService;
        bool& repositoryInitialized;

        vector<string> parseCommand(const string& input) const;
        void executeCommand(const vector<string>& args);
        void showHelp() const;

    public:
        ConsoleView(
            service::RepositoryService& repositoryService,
            service::WorkspaceService& workspaceService,
            service::CommitService& commitService,
            service::HistoryService& historyService,
            bool& repositoryInitialized
        );

        void run();
    };
}
