#include <cstdio>
#include <vector>
static int from_const, from_plain;
struct T {
    int v;
    T(int x) : v(x) {}
    T(T& o) : v(o.v) { ++from_plain; }
    T(const T& o) : v(o.v) { ++from_const; }
};
int main() {
    T a(1);
    std::vector<T> v{a, T(2), 3};
    std::printf("size %d, from non-const %d\n", int(v.size()), from_plain > 1);
}
