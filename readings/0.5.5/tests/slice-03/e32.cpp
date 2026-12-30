#include <cstdio>
#include <functional>
template <class T> struct Name { static constexpr int v = 0; };
template <class T> struct Name<std::function<T>> { static constexpr int v = 1; };
int main() { std::printf("%d %d\n", Name<std::function<int>>::v, Name<int>::v); }
