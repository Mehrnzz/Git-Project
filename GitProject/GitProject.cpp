
#include "Storage/RepositoryStorage.h"
#include "Service/RepositoryService.h"
#include "Service/WorkspaceService.h"
#include "Service/CommitService.h"
#include "Service/HistoryService.h"
#include "View/ConsoleView.h"

#include <filesystem>
#include <iostream>

using namespace std;

int main(int argc, char* argv[])
{
    try
    {
        filesystem::path workingPath =
            argc > 1
            ? filesystem::absolute(argv[1])
            : filesystem::current_path();

        filesystem::path metadataPath = workingPath / ".mygit";

        mygit::storage::RepositoryStorage storage(
            metadataPath.string()
        );

        mygit::service::RepositoryService repositoryService(storage);
        mygit::service::WorkspaceService workspaceService(storage);
        mygit::service::CommitService commitService(storage);
        mygit::service::HistoryService historyService(storage);

        bool repositoryInitialized =
            filesystem::exists(metadataPath / "HEAD");

        mygit::view::ConsoleView console(
            repositoryService,
            workspaceService,
            commitService,
            historyService,
            repositoryInitialized
        );

        console.run();
    }
    catch (const exception& ex)
    {
        cerr << "Fatal error: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}
