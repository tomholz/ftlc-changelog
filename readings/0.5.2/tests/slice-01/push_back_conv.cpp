#include <cstdio>
#include <vector>
struct X {
    operator int() { return 1; }
    operator int() const { return 2; }
    template <class T> void other(T) {}
};
struct Y {
    operator int() { return 5; }
    template <class T> void other(T) {}
};
int main() { std::vector<int> v; X x; v.push_back(x); Y y; v.push_back(y); std::printf("%d %d\n", v[0], v[1]); }
