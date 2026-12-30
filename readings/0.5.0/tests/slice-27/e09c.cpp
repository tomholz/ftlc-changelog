// Which of several overloaded templates an explicit specialization with given arguments belongs to.
#include <cstdio>
template <class T> int f(T&) { return 1; }
template <class T> int f(const T&) { return 2; }
template <class T> int f(T&&) { return 3; }
template <> int f<int>(const int&) { return 20; }
template <> int f<int>(int&) { return 10; }
template <> int f<int>(int&&) { return 30; }
int main() { int i = 0; const int c = 0; double d = 0; std::printf("%d %d %d %d\n", f(i), f(c), f(1), f(d)); }
