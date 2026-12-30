#include <cstdio>
int note(int k) { std::printf("init %d\n", k); return k; }
template <class T> int slot = 1;
template <> int slot<char> = note(4);
int main() { std::puts("main"); }
