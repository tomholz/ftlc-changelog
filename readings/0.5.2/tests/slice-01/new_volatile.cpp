#include <cstdio>
#include <type_traits>
int main() {
    auto p = new volatile int(4);
    auto q = new const volatile int(5);
    std::printf("%d %d %d\n", (int)std::is_same_v<decltype(p), volatile int*>,
                (int)std::is_same_v<decltype(q), const volatile int*>, *p + *q);
    delete p; delete q;
}
