#include <cstdio>
#include <string>
struct D { const char* n; ~D() { std::printf("~%s\n", n); } };
int thr(int x) { if (x > 2) throw x; return x; }
template <class T> struct Lazy {
    std::string s = std::string("m") + std::to_string(thr(3));
    Lazy() = default;
};
template <class T> int dflt(T t, int n = [] { D d{"dflt"}; try { return thr(5); } catch (int e) { return e; } }()) { return n + int(t); }
int main() {
    D a{"a"};
    try { D b{"b"}; std::string st = "st"; std::printf("%d\n", dflt(1)); Lazy<int> z; std::puts("no"); } catch (int e) { std::printf("caught %d\n", e); }
    for (int i = 0; i < 2; ++i) { D c{"c"}; if (dflt(2L) == 7) continue; }
}
