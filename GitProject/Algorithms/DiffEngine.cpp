
#include "DiffEngine.h"

using namespace std;

string DiffEngine::createConflict(
    const string& ours,
    const string& theirs)
{
    string result;

    result += "<<<<<<< ours\n";
    result += ours;

    if (!ours.empty() && ours.back() != '\n')
    {
        result += "\n";
    }

    result += "=======\n";

    result += theirs;

    if (!theirs.empty() && theirs.back() != '\n')
    {
        result += "\n";
    }

    result += ">>>>>>> theirs\n";

    return result;
}
