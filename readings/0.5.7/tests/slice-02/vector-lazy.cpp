#include <cstdio>
#include <vector>
template <class T> struct Big { T a[5]; };
std::vector<Big<int>>& get();
int main() {
    auto* p = get().data();
    printf("%d\n", int((char*)(p + 1) - (char*)p));
    printf("%d\n", get().data()[1].a[2]);
}
std::vector<Big<int>>& get() { static std::vector<Big<int>> v(3); v[1].a[2] = 8; return v; }
