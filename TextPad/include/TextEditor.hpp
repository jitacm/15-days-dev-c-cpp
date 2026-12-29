#ifndef TEXT_EDITOR_HPP
#define TEXT_EDITOR_HPP
#include <string>
#include <vector>
class TextEditor {
    std::vector<std::string> lines;
    std::string filename;
    bool dirty = false;
    int selectLine() const;
    bool askSearch(std::string &query, bool &ignoreCase) const;

  public:
    bool changed() const { return dirty; }
    bool mayDiscard() const;
    void status() const;
    void newDocument();
    void open();
    void view() const;
    void append();
    void edit();
    void removeLine();
    void find() const;
    void replaceAll();
    void save(bool as);
};
#endif
