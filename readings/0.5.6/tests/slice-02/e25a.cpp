#include <cstdio>
#include <string>
struct D { const char* n; ~D() { std::printf("~%s\n", n); } };
template <class T> struct Box {
    static auto get(T x) { D in{"in"}; for (int i = 0; i < 3; ++i) { D l{"loop"}; if (i == 1) break; if (i == 0) continue; } if (x) return x + 1; return x; }
    int v = [] { D q{"q"}; return 4; }();
};
template <class T, class U = decltype([] { D k{"k"}; return 1; }())> U deflt() { return U(7); }
int main() {
    D a{"a"};
    { D b{"b"}; { D c{"c"}; std::printf("%d\n", Box<int>::get(5)); Box<long> x; std::printf("%d %d\n", x.v, deflt<int>()); } }
}
