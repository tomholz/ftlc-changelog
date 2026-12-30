#include <cstdio>
#include <string>
#include <vector>
namespace N { namespace s = std; s::string a = "in"; }
int main() { N::s::string b = "out"; N::s::vector<int> v{1, 2}; printf("%s %s %zu\n", N::a.c_str(), b.c_str(), v.size()); }
