// A function declared next to a template of the same name and defined after an unnamed namespace has a third one.
#include <cstdio>
template <class T> int f(T*) { return 1; }
int f(int);
int use() { return f(1); }
namespace { int f(char) { return 5; } }
int f(int x) { return x + 10; }
int main() { std::printf("%d %d\n", use(), f('a')); }
