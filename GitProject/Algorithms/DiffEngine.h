
#pragma once

#include <string>

using namespace std;

class DiffEngine
{
public:

    static string createConflict(
        const string& ours,
        const string& theirs
    );
};
