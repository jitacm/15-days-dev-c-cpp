#include "TextEditor.hpp"
#include "TextSearch.hpp"
#include "Utils.hpp"
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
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
bool TextEditor::askSearch(string &query, bool &ignoreCase) const {
    if (lines.empty()) {
        cout << "Empty document.\n";
        return false;
    }
    query = line("Find: ");
    if (query.empty()) {
        cout << "Enter some text to find.\n";
        return false;
    }
    if (!validLine(query))
        return false;
    ignoreCase = confirm("Ignore case?");
    return true;
}
void TextEditor::find() const {
    string query;
    bool ignoreCase = false;
    if (!askSearch(query, ignoreCase))
        return;
    size_t matches = 0, rows = 0;
    for (size_t i = 0; i < lines.size(); i++) {
        const auto found = countMatches(lines[i], query, ignoreCase);
        if (found == 0)
            continue;
        matches += found;
        rows++;
        cout << "Line " << i + 1 << ", matches " << found << " | " << lines[i]
             << '\n';
    }
    if (matches == 0)
        cout << "No matches.\n";
    else
        cout << "Total matches " << matches << ", lines " << rows << ".\n";
}
void TextEditor::replaceAll() {
    string query;
    bool ignoreCase = false;
    if (!askSearch(query, ignoreCase))
        return;
    size_t matches = 0;
    for (const auto &row : lines)
        matches += countMatches(row, query, ignoreCase);
    if (matches == 0) {
        cout << "No matches.\n";
        return;
    }
    const auto replacement = line("Replace with: ");
    if (!validLine(replacement))
        return;
    if (!confirm("Replace " + to_string(matches) + " matches?")) {
        cout << "Nothing replaced.\n";
        return;
    }
    for (auto &row : lines) {
        auto updated = replaceMatches(row, query, replacement, ignoreCase);
        if (updated != row) {
            row.swap(updated);
            dirty = true;
        }
    }
    cout << "Matches replaced: " << matches << ".\n";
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
