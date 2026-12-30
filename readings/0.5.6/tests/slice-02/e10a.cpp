#include <vector>
#include <string>
#include <cstdio>
struct N { operator int() const { return 3; } };
struct P { int a, b; };
int main() {
    std::vector<std::string> v(N{}, "ab");
    std::printf("%zu %s\n", v.size(), v[0].c_str());
}
