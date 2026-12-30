#include <cstdio>
struct Tag {};
template <class T> struct Peek;
class Plain {
    struct Tag {};
    friend struct Peek<Tag>;
    int w = 12;
public:
    using T = Tag;
};
template <class T> struct Peek { static int b(Plain& p) { return p.w; } };
int main() { Plain p; std::printf("%d\n", Peek<Plain::T>::b(p)); }
