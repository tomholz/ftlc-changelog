#include <cstdio>
#include <span>
#include <vector>
int sum(std::span<const int* const> s) { int r = 0; for (auto p : s) r += *p; return r; }
int main() {
    int a = 3, b = 4;
    std::vector<int*> v{&a, &b};
    std::span<int*> s(v);
    std::printf("%d %d\n", sum(v), sum(s));
}
