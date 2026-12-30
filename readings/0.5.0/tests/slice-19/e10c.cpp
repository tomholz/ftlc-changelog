#include <cstdio>
void f(int a, int b = 7) { std::printf("%d%d ", a, b); }
int main() {
    void f(int, int);
    f(1);
}
