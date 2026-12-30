#include <string>
#include <cstdio>
struct D : std::string { using std::string::string; };
int main() {
    std::string s = "abcabc"; D d("ca");
    std::printf("%zu %zu %d\n", s.find(d), s.rfind(d), int(s.contains('b')));
    s.resize({}); std::printf("%zu\n", s.size());
}
