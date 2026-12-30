#include <cstdio>
namespace cfg { using Id = unsigned char; enum class Kind { a, b }; }
template <cfg::Id V> int size() { return (int)sizeof(V) * 1000 + V; }
template <cfg::Id V> struct Box { static constexpr int s = sizeof(V); };
struct S {
    struct cfg { using Id = long; };
    int f() { return size<3>() + Box<4>::s; }
};
int main() { S s; std::printf("%d\n", s.f()); }
