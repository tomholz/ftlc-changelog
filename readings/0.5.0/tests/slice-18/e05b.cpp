#include <cstdio>
template <class T> struct Tree {
    struct Leaf : Tree { int id = 9; };
    T v = 1;
};
int main() { Tree<int>::Leaf l; std::printf("%d %d\n", l.v, l.id); }
