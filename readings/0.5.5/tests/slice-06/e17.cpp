// The address of a function as a template argument inside a requires-expression.
#include <cstdio>
inline int f() { return 1; }
inline int h() { return 2; }
template <int (*F)()> struct W { static constexpr bool is_f = F == &f; };
template <class T> bool check() { return requires { requires W<&f>::is_f; } && !requires { requires W<&h>::is_f; }; }
int main() {
    bool a = requires { requires W<&f>::is_f; };
    std::printf("%d %d\n", a, check<int>());
}
