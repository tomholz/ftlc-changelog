#include <cstdio>
template <void (*F)()> void call() { F(); }
void other();
