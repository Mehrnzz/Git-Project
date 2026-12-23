
#include "Hasher.h"

#include <openssl/evp.h>

#include <sstream>
#include <iomanip>
#include <stdexcept>

using namespace std;

string Hasher::hashObject(
    const string& type,
    const string& content)
{
    if (type != "blob" && type != "commit")
    {
        throw invalid_argument("Invalid object type");
    }

    string header = type + " " + to_string(content.size());

    header.push_back('\0');

    string input = header + content;

    unsigned char digest[EVP_MAX_MD_SIZE];

    unsigned int digestLength = 0;

    int result = EVP_Digest(
        input.data(),
        input.size(),
        digest,
        &digestLength,
        EVP_sha1(),
        nullptr
    );

    if (result != 1 || digestLength != 20)
    {
        throw runtime_error("SHA-1 calculation failed");
    }

    ostringstream output;

    output << hex << setfill('0');

    for (unsigned int i = 0; i < digestLength; i++)
    {
        output << setw(2) << static_cast<int>(digest[i]);
    }

    return output.str();
}

string Hasher::hashBlob(const string& content)
{
    return hashObject("blob", content);
}

string Hasher::hashCommit(const string& commitContent)
{
    return hashObject("commit", commitContent);
}
