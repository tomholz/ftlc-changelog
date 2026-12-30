#include <cstdio>
#include <string>
constexpr int g(int x) { if (x > 100) throw 1; return x; }
std::string mk(int x) { if (x > 100) throw 1; return std::to_string(x); }
template <class T> struct X {
    static constexpr int v = g(3);
    int arr[g(2)] = {g(1), g(2)};
    static inline std::string s = mk(4) + mk(5);
    std::string m = mk(6) + mk(7);
    int f(std::string a = mk(8) + mk(9)) { return int(a.size()) + v; }
};
template <class T, int N = g(5)> int h(T, std::string a = mk(N)) { return N + int(a.size()); }
int main() {
    std::string st = "outer"; std::string st2 = mk(1);
    try { std::string in = mk(2); X<int> x; std::printf("%d %d %s %s %d %d\n", x.v, x.arr[1], x.s.c_str(), x.m.c_str(), x.f(), h(1.5)); mk(101); } catch (int e) { std::printf("c%d %s\n", e, st.c_str()); }
}
