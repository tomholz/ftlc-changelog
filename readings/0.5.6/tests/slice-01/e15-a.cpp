#include <cstdio>
#include <string>
#include <vector>
int main() {
    int a[] = {1, 2, 3}; std::vector<int> v; std::string s;
    v.assign<int*>(a, a + 3);
    v.insert<const int*>(v.end(), a, a + 2);
    const char* t = "xyz";
    s.append<const char*>(t, t + 2);
    std::printf("%zu %s\n", v.size(), s.c_str());
}
