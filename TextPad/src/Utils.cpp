#include "Utils.hpp"
#include <iostream>
#include <sstream>

std::string line(const std::string &prompt) {
    std::cout << prompt;
    std::string s;
    if (!std::getline(std::cin, s))
        throw EndInput{};
    if (!s.empty() && s.back() == '\r')
        s.pop_back();
    return s;
}
std::string text(const std::string &prompt, std::size_t limit) {
    for (;;) {
        auto s = line(prompt);
        auto start = s.find_first_not_of(" \t");
        if (start != std::string::npos) {
            s = s.substr(start, s.find_last_not_of(" \t") - start + 1);
            if (s.size() <= limit &&
                s.find_first_of("\t\r\033") == std::string::npos &&
                s.find('\0') == std::string::npos)
                return s;
        }
        std::cout << "Enter 1 to " << limit << " bytes of plain text.\n";
    }
}
bool parse(const std::string &s, int low, int high, int &value) {
    std::istringstream in(s);
    char extra;
    return (in >> value) && !(in >> extra) && value >= low && value <= high;
}
int number(const std::string &prompt, int low, int high) {
    for (;;) {
        int n;
        if (parse(line(prompt), low, high, n))
            return n;
        std::cout << "Enter a whole number from " << low << " to " << high
                  << ".\n";
    }
}
bool confirm(const std::string &prompt) {
    auto s = line(prompt + " [y/N]: ");
    return s == "y" || s == "Y";
}
