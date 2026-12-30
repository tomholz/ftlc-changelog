#include <cstdio>
template <class T> struct Peek;
template <class T> class Box {
    using Self = Box;
    using Elem = T;
    friend struct Peek<Elem>;
    int v = 11;
};
class Plain {
    struct Tag {};
    friend struct Peek<Tag>;
    int w = 12;
public:
    using T = Tag;
};
template <class T> struct Peek { static int a(Box<T>& b) { return b.v; } static int b(Plain& p) { return p.w; } };
int main() { Box<int> b; Plain p; std::printf("%d %d\n", Peek<int>::a(b), Peek<Plain::T>::b(p)); }
