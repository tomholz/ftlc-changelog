#include <cstdio>
constexpr int f() {
    const int a[2] = {1, 2};
    const_cast<int&>(a[0]) = 5;
    return a[0];
}
constexpr int x = f();
int main() { std::printf("%d\n", x); }
