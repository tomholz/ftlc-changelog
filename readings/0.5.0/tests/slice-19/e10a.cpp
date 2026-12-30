#include <cstdio>
void f(int a, int b) { std::printf("%d%d ", a, b); }
int main() {
    void f(int, int = 2);
    void f(int = 1, int);
    f();
    std::puts("");
}
