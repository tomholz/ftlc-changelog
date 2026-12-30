#include <cstdio>
struct S { static int f(long long p) { return (int)p + 1; } static int g(int* p) { return *p; } };
void* volatile d1;
void* volatile d2;
int main() {
    int (*p)(long long) = &S::f;
    int (*q)(int*) = &S::g;
    d1 = (void*)p;
    d2 = (void*)q;
    int x = 8;
    printf("%d %d\n", ((int (*)(unsigned long))d1)(41), ((int (*)(const char*))d2)((const char*)&x));
}
