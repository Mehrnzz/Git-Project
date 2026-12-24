
#include "ConsoleView.h"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace mygit::view
{
    ConsoleView::ConsoleView(
        service::RepositoryService& repositoryService,
        service::WorkspaceService& workspaceService,
        service::CommitService& commitService,
        service::HistoryService& historyService,
        bool& repositoryInitialized
    )
        : repositoryService(repositoryService),
        workspaceService(workspaceService),
        commitService(commitService),
        historyService(historyService),
        repositoryInitialized(repositoryInitialized)
    {
    }

    vector<string> ConsoleView::parseCommand(const string& input) const
    {
        vector<string> args;
        string current;
        bool insideQuotes = false;

        for (char ch : input)
        {
            if (ch == '"')
            {
                insideQuotes = !insideQuotes;
            }
            else if (ch == ' ' && !insideQuotes)
            {
                if (!current.empty())
                {
                    args.push_back(current);
                    current.clear();
                }
            }
            else
            {
                current += ch;
            }
        }

        if (insideQuotes)
        {
            throw runtime_error("Unclosed quotation mark.");
        }

        if (!current.empty())
        {
            args.push_back(current);
        }

        return args;
    }

    void ConsoleView::showHelp() const
    {
        cout << "\nAvailable commands:\n";
        cout << "  git init\n";
        cout << "  git register \"name\" email\n";
        cout << "  git add <file_path>\n";
        cout << "  git rm <file_path>\n";
        cout << "  git ls-files\n";
        cout << "  git commit -m \"message\"\n";
        cout << "  git status\n";
        cout << "  git log\n";
        cout << "  help\n";
        cout << "  exit\n\n";
    }

    void ConsoleView::executeCommand(const vector<string>& args)
    {
        if (args.empty())
        {
            return;
        }

        if (args[0] == "help")
        {
            showHelp();
            return;
        }

        if (args[0] == "exit")
        {
            return;
        }

        if (args[0] != "git")
        {
            throw runtime_error("Commands must start with git.");
        }

        if (args.size() < 2)
        {
            throw runtime_error("Missing git command.");
        }

        const string& command = args[1];

        if (command == "init")
        {
            if (args.size() != 2)
            {
                throw runtime_error("Usage: git init");
            }

            repositoryService.initializeRepository();
            repositoryInitialized = true;

            cout << "Initialized empty repository.\n";
            return;
        }

        if (!repositoryInitialized)
        {
            throw runtime_error("Repository not initialized. Run git init first.");
        }

        if (command == "register")
        {
            if (args.size() != 4)
            {
                throw runtime_error("Usage: git register \"name\" email");
            }

            repositoryService.registerUser(args[2], args[3]);

            cout << "Author set to "
                << args[2] << " <" << args[3] << ">\n";
            return;
        }

        if (command == "add")
        {
            if (args.size() != 3)
            {
                throw runtime_error("Usage: git add <file_path>");
            }

            workspaceService.addFile(args[2]);

            cout << "File staged: " << args[2] << '\n';
            return;
        }

        if (command == "rm")
        {
            if (args.size() != 3)
            {
                throw runtime_error("Usage: git rm <file_path>");
            }

            workspaceService.removeFile(args[2]);

            cout << "File removed: " << args[2] << '\n';
            return;
        }

        if (command == "ls-files")
        {
            if (args.size() != 2)
            {
                throw runtime_error("Usage: git ls-files");
            }

            vector<string> files = workspaceService.listTrackedFiles();

            if (files.empty())
            {
                cout << "No tracked files.\n";
                return;
            }

            for (const auto& file : files)
            {
                cout << file << '\n';
            }

            return;
        }

        if (command == "commit")
        {
            if (args.size() != 4 || args[2] != "-m")
            {
                throw runtime_error("Usage: git commit -m \"message\"");
            }

            string commitId = commitService.createCommit(args[3]);

            cout << "[" << commitId.substr(0, 7)
                << "] " << args[3] << '\n';
            return;
        }

        if (command == "status")
        {
            if (args.size() != 2)
            {
                throw runtime_error("Usage: git status");
            }

            cout << workspaceService.getStatus() << '\n';
            return;
        }

        if (command == "log")
        {
            if (args.size() != 2)
            {
                throw runtime_error("Usage: git log");
            }

            vector<core::Commit> history = historyService.getHistory();

            if (history.empty())
            {
                cout << "No commits yet.\n";
                return;
            }

            for (const auto& commit : history)
            {
                cout << "commit " << commit.getId() << '\n';
                cout << "Author: "
                    << commit.getAuthorName()
                    << " <" << commit.getAuthorEmail() << ">\n";
                cout << "Date: " << commit.getDate() << '\n';
                cout << "    " << commit.getMessage() << "\n\n";
            }

            return;
        }

        throw runtime_error("Unknown command. Type help.");
    }

    void ConsoleView::run()
    {
        string input;

        cout << "mygit-cli\n";
        cout << "Type help to see available commands.\n";

        while (true)
        {
            cout << "\nmygit> ";

            if (!getline(cin, input))
            {
                break;
            }

            try
            {
                vector<string> args = parseCommand(input);

                if (!args.empty() && args[0] == "exit")
                {
                    break;
                }

                executeCommand(args);
            }
            catch (const exception& ex)
            {
                cout << "Error: " << ex.what() << '\n';
            }
        }
    }
}
