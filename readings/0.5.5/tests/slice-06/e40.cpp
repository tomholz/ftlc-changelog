// Specializations of a member class template inside the class, with constraints and with an empty parameter list.
#include <cstdio>
struct S {
    template <class T, class U> struct In { static constexpr int v = 1; };
    template <> struct In<char, int> { static constexpr int v = 3; };
    template <class T> requires (sizeof(T) == 8) struct In<T, T> { static constexpr int v = 2; };
};
int main() { std::printf("%d%d%d\n", S::In<char, char>::v, S::In<long, long>::v, S::In<char, int>::v); }
