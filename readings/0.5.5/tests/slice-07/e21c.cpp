#include <atomic>
#include <cstdio>
std::atomic<int> flag{1};
int word = 1;
__attribute__((noinline)) int by_exchange(std::atomic<int>* a, int* p) {
    int r;
    if (a->exchange(5)) r = a->load(std::memory_order_relaxed) * 3 + 1;
    else r = a->load(std::memory_order_relaxed) * 3 + 2;
    return r + *p;
}
__attribute__((noinline)) int change(int* p) { *p += 6; return *p & 1; }
__attribute__((noinline)) int by_call(int* p, int a, int b) {
    int r;
    if (change(p)) r = *p + a;
    else r = *p - b;
    return r;
}
__attribute__((noinline)) int by_sync(int* p, int a, int b) {
    int r;
    if (__sync_lock_test_and_set(p, 9)) r = *p + a;
    else r = *p - b;
    return r;
}
int main() {
    int zero = 0, w = 1, s = 1;
    std::printf("%d\n", by_exchange(&flag, &zero));
    std::printf("%d %d\n", by_call(&w, 100, 200), by_sync(&s, 100, 200));
}
