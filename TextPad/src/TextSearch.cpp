#include "TextSearch.hpp"
using namespace std;

static string foldAscii(string s) {
    for (char &c : s)
        if (c >= 'A' && c <= 'Z')
            c = static_cast<char>(c - 'A' + 'a');
    return s;
}
size_t countMatches(const string &row, const string &query, bool ignoreCase) {
    if (query.empty())
        return 0;
    const string text = ignoreCase ? foldAscii(row) : row;
    const string wanted = ignoreCase ? foldAscii(query) : query;
    size_t count = 0;
    for (size_t at = text.find(wanted); at != string::npos;
         at = text.find(wanted, at + wanted.size()))
        count++;
    return count;
}
string replaceMatches(const string &row, const string &query,
                      const string &replacement, bool ignoreCase) {
    if (query.empty())
        return row;
    // Folding keeps every byte offset, so matches map straight onto the row.
    const string text = ignoreCase ? foldAscii(row) : row;
    const string wanted = ignoreCase ? foldAscii(query) : query;
    string result;
    size_t copied = 0;
    for (size_t at = text.find(wanted); at != string::npos;
         at = text.find(wanted, copied)) {
        result.append(row, copied, at - copied);
        result += replacement;
        copied = at + wanted.size();
    }
    return result.append(row, copied, string::npos);
}
