#include <cstdio>
template <int N> struct size { char pad[N]; };
template <class T> constexpr int width = sizeof(size<2>) + sizeof(T);
struct Base { template <int N> struct size { char pad[N * 20]; }; };
struct C : Base {
    char m[width<int>];
    static constexpr int k = width<short>;
};
int main() { std::printf("%d %d %d\n", (int)sizeof(C::m), C::k, width<char>); }
