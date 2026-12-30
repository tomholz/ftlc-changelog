// the same test where a null pointer has been bound to the reference (undefined behaviour)
#include <cstdio>
static inline bool there(const int* p) { return p != nullptr; }
__attribute__((noinline)) int f(const int& r) { return there(&r) ? 1 : 0; }
int main() { int* volatile p = nullptr; std::printf("%d\n", f(*p)); }
