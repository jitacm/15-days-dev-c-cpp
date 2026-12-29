#ifndef TEXT_SEARCH_HPP
#define TEXT_SEARCH_HPP
#include <cstddef>
#include <string>
// Literal matching, left to right and without overlaps. An empty query matches
// nothing. Ignoring case applies to ASCII letters only.
std::size_t countMatches(const std::string &row, const std::string &query,
                         bool ignoreCase);
// Inserted text is never searched again, so replacing "a" with "aa" ends.
std::string replaceMatches(const std::string &row, const std::string &query,
                           const std::string &replacement, bool ignoreCase);
#endif
