#include <cstdio>
extern "C" int impl(const void* p, unsigned n);
extern "C" void* impl_address(void);
int main() { std::printf("%d %d\n", impl("A", 2), (void*)impl == impl_address()); }
