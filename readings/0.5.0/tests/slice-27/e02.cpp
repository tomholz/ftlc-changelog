// Two overloads declared inside a block that also hide a third one outside it.
#include <cstdio>
int f(int) { return 1; }
int f(double) { return 2; }
int f(const char*) { return 3; }
int main() {
    int f(int);
    int f(double);
    std::printf("%d %d\n", f(1), f(2.5));
}
