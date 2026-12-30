// A static reference that adds const inside a pointer binds to the object itself.
#include <cstdio>
int a = 1, b = 2;
int* p = &a;
const int* const& at_namespace = p;
int main() {
    static const int* const& local = p;
    p = &b;
    std::printf("%d %d\n", *at_namespace, *local);
}
