#include <cstdio>
int hit = 0;
int f(int x) { hit += x; return x; }
int main() {
    int a = 4;
    int((a + 1) * f(2));
    int((f(a)) + f(1));
    std::printf("%d\n", hit);
}
