#include <cstdio>
#include <vector>
struct S {
    int v = 3;
    template <class T> operator std::vector<std::vector<T>>(this const S& self) { return std::vector<std::vector<T>>(self.v); }
};
int main() { S s; std::vector<std::vector<int>> p = s; std::printf("%d\n", (int)p.size()); }
