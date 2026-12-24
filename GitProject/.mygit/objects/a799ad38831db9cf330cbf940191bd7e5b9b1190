
#pragma once

#include <string>

using namespace std;

class Hasher
{
public:

    static string hashBlob(const string& content);

    static string hashCommit(const string& commitContent);

private:

    static string hashObject(
        const string& type,
        const string& content
    );
};
