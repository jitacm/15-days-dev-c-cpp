#ifndef UTILS_HPP
#define UTILS_HPP
#include <stdexcept>
#include <string>
struct EndInput {};
std::string line(const std::string &prompt);
std::string text(const std::string &prompt, std::size_t limit);
bool parse(const std::string &s, int low, int high, int &value);
int number(const std::string &prompt, int low, int high);
bool confirm(const std::string &prompt);
#endif
