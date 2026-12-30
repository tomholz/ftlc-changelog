#include <cstdio>
struct Base { template <class T> struct Box { T v; }; template <class T> using Ptr = T*; };
struct Der : Base {
    struct In { Box<int> b{5}; Ptr<int> p = &b.v; int get() { Box<long> l{3}; return *p + (int)l.v; } };
};
int main() { Der::In i; std::printf("%d\n", i.get()); }
