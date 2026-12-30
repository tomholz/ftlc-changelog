#include <cstdio>
inline bool present() { extern int not_defined_anywhere __attribute__((weak)); return &not_defined_anywhere != nullptr; }
int main() { printf("%d\n", present()); }
