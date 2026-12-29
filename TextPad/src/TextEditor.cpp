#include "TextEditor.hpp"
#include "Utils.hpp"
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <cctype>
#include <sstream>
using namespace std;
namespace fs = std::filesystem;

void TextEditor::status() const {
    cout << "File: " << (filename.empty() ? "[untitled]" : filename)
         << (dirty ? " * unsaved" : "") << '\n';
}
bool TextEditor::mayDiscard() const {
    return !dirty || confirm("Discard unsaved changes?");
}
void TextEditor::newDocument() {
    if (!mayDiscard())
        return;
    lines.clear();
    filename.clear();
    dirty = false;
    cout << "New document ready.\n";
}
void TextEditor::open() {
    auto path = text("Open path: ", 512);
    error_code ec;
    if (!fs::is_regular_file(path, ec)) {
        cout << "File missing or inaccessible.\n";
        return;
    }
    ifstream file(path);
    if (!file) {
        cout << "Cannot open file.\n";
        return;
    }
    // Read into a temporary document so failures preserve current edits.
    vector<string> incoming;
    string row;
    while (getline(file, row)) {
        if (!row.empty() && row.back() == '\r')
            row.pop_back();
        if (row.find('\0') != string::npos ||
            row.find('\033') != string::npos || incoming.size() >= 100000) {
            cout
                << "Unsupported document. Use plain text up to 100000 lines.\n";
            return;
        }
        incoming.push_back(row);
    }
    if (file.bad() || !file.eof()) {
        cout << "Read failed.\n";
        return;
    }
    if (!mayDiscard())
        return;
    lines.swap(incoming);
    filename = path;
    dirty = false;
    cout << "Opened " << lines.size() << " lines.\n";
}
void TextEditor::view() const {
    if (lines.empty())
        cout << "Empty document.\n";
    for (size_t i = 0; i < lines.size(); i++)
        cout << setw(5) << i + 1 << " | " << lines[i] << '\n';
}
static bool validLine(const string &s) {
    if (s.find('\0') != string::npos || s.find('\033') != string::npos) {
        cout << "Plain text only.\n";
        return false;
    }
    return true;
}
void TextEditor::append() {
    if (lines.size() >= 100000) {
        cout << "Line limit reached.\n";
        return;
    }
    auto s = line("Text: ");
    if (!validLine(s))
        return;
    lines.push_back(s);
    dirty = true;
    cout << "Line added.\n";
}
int TextEditor::selectLine() const {
    if (lines.empty()) {
        cout << "Empty document.\n";
        return -1;
    }
    return number("Line number: ", 1, static_cast<int>(lines.size())) - 1;
}
void TextEditor::edit() {
    int i = selectLine();
    if (i < 0)
        return;
    auto s = line("Replacement: ");
    if (!validLine(s) || s == lines[i])
        return;
    lines[i] = s;
    dirty = true;
    cout << "Line updated.\n";
}
void TextEditor::removeLine() {
    int i = selectLine();
    if (i < 0 || !confirm("Delete selected line?"))
        return;
    lines.erase(lines.begin() + i);
    dirty = true;
    cout << "Line deleted.\n";
}
void TextEditor::save(bool as) {
    auto path = as || filename.empty() ? text("Save path: ", 512) : filename;
    error_code ec;
    auto state = fs::symlink_status(path, ec);
    if (ec && ec != errc::no_such_file_or_directory) {
        cout << "Cannot inspect destination.\n";
        return;
    }
    if (fs::exists(state)) {
        if (!fs::is_regular_file(state)) {
            cout << "Choose a regular file.\n";
            return;
        }
        if (!confirm("Overwrite " + path + "?")) {
            cout << "Save cancelled.\n";
            return;
        }
    }
    ofstream out(path);
    if (!out) {
        cout << "Cannot write file.\n";
        return;
    }
    for (const auto &row : lines)
        out << row << '\n';
    out.close();
    if (!out) {
        cout << "Write failed. Check destination.\n";
        return;
    }
    filename = path;
    dirty = false;
    cout << "Saved " << filename << ".\n";
}
static string lowerCase(const string &s) {
    string result = s;
    for (char &ch : result)
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    return result;
}
void TextEditor::findText() const {
    if (lines.empty()) {
        cout << "Empty document.\n";
        return;
    }
    auto query = text("Find: ", 512);
    if (query.empty()) {
        cout << "Nothing to search.\n";
        return;
    }
    string needle = lowerCase(query);
    size_t totalMatches = 0;
    size_t matchedLines = 0;
    for (size_t i = 0; i < lines.size(); i++) {
        string haystack = lowerCase(lines[i]);
        size_t count = 0;
        size_t pos = haystack.find(needle);
        while (pos != string::npos) {
            count++;
            pos = haystack.find(needle, pos + needle.size());
        }
        if (count > 0) {
            matchedLines++;
            totalMatches += count;
            cout << setw(5) << i + 1 << " | " << lines[i] << "  ("
                 << count << (count == 1 ? " match" : " matches") << ")\n";
        }
    }
    if (totalMatches == 0)
        cout << "No matches for \"" << query << "\".\n";
    else
        cout << "Found " << totalMatches
             << (totalMatches == 1 ? " match" : " matches") << " in "
             << matchedLines
             << (matchedLines == 1 ? " line" : " lines") << ".\n";
}
void TextEditor::statistics() const {
    if (lines.empty()) {
        cout << "Empty document.\n";
        return;
    }
    size_t blankLines = 0;
    size_t words = 0;
    size_t characters = 0;
    size_t charactersNoSpaces = 0;
    size_t sentences = 0;
    size_t longestLine = 0;
    size_t longestLength = 0;
    for (size_t i = 0; i < lines.size(); i++) {
        const string &row = lines[i];
        characters += row.size();
        if (row.size() > longestLength) {
            longestLength = row.size();
            longestLine = i + 1;
        }
        bool blank = true;
        for (char ch : row) {
            if (!isspace(static_cast<unsigned char>(ch))) {
                blank = false;
                charactersNoSpaces++;
            }
            if (ch == '.' || ch == '!' || ch == '?')
                sentences++;
        }
        if (blank)
            blankLines++;
        istringstream stream(row);
        string word;
        while (stream >> word)
            words++;
    }
    size_t textLines = lines.size() - blankLines;
    cout << "Document Statistics\n";
    cout << "-------------------\n";
    cout << "File: " << (filename.empty() ? "[untitled]" : filename)
         << '\n';
    cout << "Total lines: " << lines.size() << '\n';
    cout << "Text lines: " << textLines << '\n';
    cout << "Blank lines: " << blankLines << '\n';
    cout << "Words: " << words << '\n';
    cout << "Characters: " << characters << '\n';
    cout << "Characters (no spaces): " << charactersNoSpaces << '\n';
    cout << "Sentences: " << sentences << '\n';
    cout << "Longest line: " << longestLine << " (" << longestLength
         << " characters)\n";
    if (textLines > 0)
        cout << "Average words per text line: " << fixed
             << setprecision(2)
             << static_cast<double>(words) / textLines << '\n';
}