#include <cstdio>
#include <type_traits>
template <class T, class... U> concept OneOf = (std::is_same_v<T, U> || ...);
template <class T> concept Small = sizeof(T) < 8;
template <class T> concept SmallOne = OneOf<T, int, long> && Small<T>;
template <OneOf<int, long> T> const char* pick(T) { return "one of"; }
template <SmallOne T> const char* pick(T) { return "small one of"; }
int main() { std::puts(pick(1)); std::puts(pick(1L)); }
