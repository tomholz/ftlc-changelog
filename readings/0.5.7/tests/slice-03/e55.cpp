#include <cstdio>
struct X {
    int v;
    bool operator==(int o) const { std::puts("member"); return v == o; }
};
struct Y { int v; };
struct Z { int v; };
bool operator==(const Y& a, const Z& b) { return a.v == b.v; }
template <class T> bool operator!=(const Y& a, const T& b) { std::puts("tmpl"); return a.v != b.v; }
int main() { Y y{1}; Z z{1}; std::printf("%d\n", z == y); }
