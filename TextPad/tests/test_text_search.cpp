#include "TextSearch.hpp"
#include <algorithm>
#include <iostream>
#include <string>
using std::string;

static int failures = 0;
template <typename T>
static void expect(const char *name, const T &actual, const T &wanted) {
    if (actual == wanted)
        return;
    failures++;
    std::cerr << "FAILED " << name << ": got [" << actual << "], expected ["
              << wanted << "]\n";
}
static void expectCount(const char *name, const string &row,
                        const string &query, bool ignoreCase,
                        std::size_t wanted) {
    expect(name, countMatches(row, query, ignoreCase), wanted);
}

int main() {
    expectCount("repeated match", "one two one", "one", false, 2);
    expectCount("matches do not overlap", "aaaa", "aa", false, 2);
    expectCount("no match", "abc", "x", false, 0);
    expectCount("empty query", "abc", "", false, 0);
    expectCount("empty row", "", "a", false, 0);
    expectCount("query longer than row", "ab", "abc", false, 0);
    expectCount("case matters by default", "Note note", "note", false, 1);
    expectCount("case ignored on request", "Note NOTE", "noTe", true, 2);
    expectCount("only letters are folded", "[ {", "{", true, 1);
    expectCount("pattern characters are literal", "a.c abc", "a.c", false, 1);

    expect("both ends", replaceMatches("x-x", "x", "yy", false),
           string("yy-yy"));
    expect("deletion", replaceMatches("a b c", " ", "", false), string("abc"));
    expect("spaces are kept", replaceMatches("  a  b", "  ", " ", false),
           string(" a b"));
    expect("empty query changes nothing", replaceMatches("abc", "", "x", true),
           string("abc"));
    // Unmatched text keeps its case, and UTF-8 bytes pass through unchanged.
    expect("other text is untouched",
           replaceMatches("CAF\xC3\x89 Note \xC3\xA9", "note", "Memo", true),
           string("CAF\xC3\x89 Memo \xC3\xA9"));

    const string grown = replaceMatches("banana", "a", "aa", false);
    expect("growing replacement ends", grown, string("baanaanaa"));
    expect("exactly twice as many",
           std::count(grown.begin(), grown.end(), 'a'),
           static_cast<std::ptrdiff_t>(6));

    if (failures)
        return 1;
    std::cout << "All text search tests passed.\n";
}
