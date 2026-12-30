#include <cstdio>
#include <utility>
template <class T, class U = void> struct Has { static constexpr int v = 0; };
template <class T> struct Has<T, decltype(std::declval<T>().size())> { static constexpr int v = 1; };
template <class T, class U> struct Same { static constexpr int v = 0; };
template <class T> struct Same<T, decltype(T() + 1)> { static constexpr int v = 1; };
template <class T, class U> struct Ptr { static constexpr int v = 0; };
template <class T> struct Ptr<T, decltype(T() + 1)*> { static constexpr int v = 1; };
template <class T, class U> struct Pr { static constexpr int v = 0; };
template <class T> struct Pr<T, std::pair<T, decltype(T() + 1)>> { static constexpr int v = 1; };
template <class T, class U> struct Lit { static constexpr int v = 0; };
template <class T> struct Lit<T, decltype(sizeof(T))> { static constexpr int v = 1; };
struct V { void size(); };
struct S { int size(); };
int main() {
    std::printf("%d %d %d\n", Has<V>::v, Has<S>::v, Has<int>::v);
    std::printf("%d %d %d\n", Same<char, int>::v, Same<double, int>::v, Same<double, double>::v);
    std::printf("%d %d %d\n", Ptr<char, int*>::v, Ptr<double, int*>::v, Ptr<double, double*>::v);
    std::printf("%d %d %d\n", Pr<char, std::pair<char, int>>::v, Pr<double, std::pair<double, int>>::v, Pr<double, std::pair<double, double>>::v);
    std::printf("%d %d\n", Lit<char, unsigned long>::v, Lit<char, int>::v);
}
