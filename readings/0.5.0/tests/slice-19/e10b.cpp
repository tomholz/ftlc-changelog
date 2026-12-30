#include <cstdio>
void f(int a, int b) { std::printf("%d%d ", a, b); }
int main() {
    void f(int, int = 2);
    f(1);
    {
        void f(int, int = 3);
        f(1);
    }
    f(1);
    std::puts("");
}
