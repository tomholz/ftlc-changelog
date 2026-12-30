#include <cstdio>
#include <string>
#include <vector>
struct S { static std::string names[3]; static const std::vector<int> v[2]; static std::string t[]; };
std::string S::names[3] = {"a", std::string("bc")};
const std::vector<int> S::v[2] = {{1, 2}, {3}};
std::string S::t[] = {"x", "yz"};
int main() { printf("%s %s %d %d %s\n", S::names[0].c_str(), S::names[1].c_str(), (int)S::v[0].size(), S::v[1][0], S::t[1].c_str()); }
