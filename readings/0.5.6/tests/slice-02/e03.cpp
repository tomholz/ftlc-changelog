#include <cstdio>
#if __has_builtin(__builtin_lt_synthesizes_from_spaceship)
int main() { std::puts("yes"); }
#else
int main() { std::puts("no"); }
#endif
