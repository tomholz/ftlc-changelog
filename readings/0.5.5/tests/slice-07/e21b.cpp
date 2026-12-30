#include <cstdio>
__attribute__((noinline)) bool change(int* p) { *p += 6; return *p & 1; }
__attribute__((noinline)) int by_call(int* p, int a, int b) {
    int r;
    if (change(p)) r = *p + a;
    else r = *p - b;
    return r;
}
__attribute__((noinline)) int by_cas(int* p, int a, int b) {
    int r;
    if (__sync_bool_compare_and_swap(p, 1, 9)) r = *p + a;
    else r = *p - b;
    return r;
}
__attribute__((noinline)) int by_set(char* p, int a, int b) {
    int r;
    if (__atomic_test_and_set(p, __ATOMIC_SEQ_CST)) r = *p + a;
    else r = *p - b;
    return r;
}
int main() {
    int w = 1, s = 1;
    char c = 0;
    std::printf("%d %d %d\n", by_call(&w, 100, 200), by_cas(&s, 100, 200), by_set(&c, 100, 200));
}
