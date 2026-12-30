#include <cstdio>
struct A { template <class T> static constexpr int size = sizeof(T); };
int main() { A a; A* p = &a; std::printf("%d %d\n", a.size<char>, p->size<int>); }
