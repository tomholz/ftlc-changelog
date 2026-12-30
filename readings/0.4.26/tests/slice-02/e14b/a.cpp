#include <cstdio>
extern "C" void* get_it(const char*, unsigned long);
int main() { char a[4] = "abc"; printf("%s\n", (char*)get_it(a, 1)); }
