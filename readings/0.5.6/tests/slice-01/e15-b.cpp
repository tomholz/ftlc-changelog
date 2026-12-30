#include <cstdio>
#include <string>
struct N { N() = default; };
int main() {
    std::string s = "ab"; const char* t = "xyz";
    s.insert<const char*>(s.begin(), t, t + 1);
    s.assign<const char*>(t, t + 2);
    std::printf("%s\n", s.c_str());
}
