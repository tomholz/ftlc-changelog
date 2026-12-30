#include <cstdio>
void f(int) { std::puts("int"); }
void f(const char*, int k) { std::printf("text %d\n", k); }
int main() {
    void f(int);
    void f(const char*, int = 4);
    f(1);
    f("a");
}
