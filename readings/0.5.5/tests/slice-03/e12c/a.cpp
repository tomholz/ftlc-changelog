#include <cstdio>
int Size(int n) { return n + 1; }
template <class T> int Shape(T) { return 2; }
int other();
int main() { std::printf("%d %d\n", Size(1) + Shape(1), other()); }
