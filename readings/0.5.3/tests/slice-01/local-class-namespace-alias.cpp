#include <cstdio>
namespace deep { namespace er { int f() { return 8; } } }
int main() {
    namespace n = deep::er;
    struct L { int g() { return n::f(); } };
    std::printf("%d\n", L().g());
}
