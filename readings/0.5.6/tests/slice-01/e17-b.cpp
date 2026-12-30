#include <cstdio>
#include <string>
std::string& operator+=(std::string& s, int n) { return s.append("<" + std::to_string(n) + ">"); }
int main() { std::string s; s += 65; s += 'b'; std::printf("%s\n", s.c_str()); }
