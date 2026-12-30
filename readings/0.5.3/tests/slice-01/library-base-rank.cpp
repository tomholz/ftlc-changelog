#include <cstdio>
#include <string>
#include <vector>
struct Name : std::string { using std::string::string; };
struct Sub : Name { using Name::Name; };
int f(const std::string&) { return 1; }
int f(const Name&) { return 2; }
struct L : std::vector<int> {}; struct M : L {};
int g(std::vector<int>*) { return 1; }
int g(L*) { return 2; }
int h(std::vector<int>&) { return 1; }
int h(L&) { return 2; }
int main() { Sub s; M m; std::printf("%d %d %d\n", f(s), g(&m), h(m)); }
