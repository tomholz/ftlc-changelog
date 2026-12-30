#include <algorithm>
#include <iostream>
#include <map>
#include <regex>
#include <string>
int f(const std::string& s) { return std::regex_match(s, std::regex("a+b*")); }
