// A using-directive that stands after a function template has no effect on ordinary lookup in it.
#include <cstdio>
namespace a { int f(int) { return 1; } }
namespace c { int f(char) { return 2; } namespace d { int f(long*) { return 3; } } }
namespace b { using namespace c; template <class T> int g(T t) { return f(t); } int k() { return f(1); } }
namespace b { using namespace a; using namespace c::d; int h() { return f(1); } }
int main() { std::printf("%d %d %d\n", b::g(1), b::k(), b::h()); }
