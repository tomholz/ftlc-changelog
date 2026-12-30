#include <cstdio>
int f(int, int b) { return 10 + b; }
int f(long) { return 1; }
int g() {
    int f(long);
    int f(int, int = 5);
    return f(1);
}
int main() { std::printf("%d\n", g()); }
