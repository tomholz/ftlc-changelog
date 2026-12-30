#include <cstdio>
#include <utility>
#include <vector>
struct S {
    int v = 3;
    template <class T, class U> operator std::pair<std::vector<T>, U>(this const S& self) { return {std::vector<T>(2), U(self.v)}; }
};
int main() { S s; std::pair<std::vector<int>, long> p = s; std::printf("%d %ld\n", (int)p.first.size(), p.second); }
